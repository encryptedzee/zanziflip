#include "ZanziFlipPrototypeEnvironment.h"
#include "ZanziFlipDivePlatform.h"
#include "ZanziFlipWaterZone.h"
#include "ZanziFlipCollectible.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AZanziFlipPrototypeEnvironment::AZanziFlipPrototypeEnvironment()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    RootComponent = SceneRoot;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Plane(TEXT("/Engine/BasicShapes/Plane.Plane"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Material(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

    if (Cube.Succeeded()) CubeMesh = Cube.Object;
    if (Plane.Succeeded()) PlaneMesh = Plane.Object;
    if (Cylinder.Succeeded()) CylinderMesh = Cylinder.Object;
    if (Sphere.Succeeded()) SphereMesh = Sphere.Object;
    if (Material.Succeeded()) BaseMaterial = Material.Object;
}

void AZanziFlipPrototypeEnvironment::BeginPlay()
{
    Super::BeginPlay();
    BuildGreyboxEnvironment();
}

void AZanziFlipPrototypeEnvironment::AddBlock(UStaticMesh* Mesh, const FVector& Location,
    const FVector& Scale, const FLinearColor& Color, bool bCollision)
{
    if (!Mesh) return;
    UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this);
    Component->SetupAttachment(RootComponent);
    Component->SetStaticMesh(Mesh);
    Component->SetRelativeLocation(Location);
    Component->SetRelativeScale3D(Scale);
    Component->SetCollisionEnabled(bCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    Component->SetCollisionResponseToAllChannels(ECR_Block);
    if (BaseMaterial)
    {
        UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
        DynamicMaterial->SetVectorParameterValue(TEXT("Color"), Color);
        Component->SetMaterial(0, DynamicMaterial);
    }
    Component->RegisterComponent();
}

void AZanziFlipPrototypeEnvironment::BuildGreyboxEnvironment()
{
    // Functional greybox only: final Zanzibar assets, materials and water simulation are later work.
    // Keep land collision separate from the non-colliding water surface so the sea remains visible.
    AddBlock(PlaneMesh, FVector(-850.0f, 0.0f, -35.0f), FVector(17.0f, 18.0f, 1.0f),
        FLinearColor(0.63f, 0.56f, 0.43f), true);
    AddBlock(PlaneMesh, FVector(3100.0f, 0.0f, -34.0f), FVector(55.0f, 45.0f, 1.0f),
        FLinearColor(0.04f, 0.32f, 0.48f), false);

    // Stone Town-inspired building masses along the land edge.
    AddBlock(CubeMesh, FVector(-250.0f, -650.0f, 230.0f), FVector(8.0f, 3.2f, 4.6f), FLinearColor(0.72f, 0.66f, 0.54f), true);
    AddBlock(CubeMesh, FVector(-850.0f, -650.0f, 180.0f), FVector(5.5f, 3.0f, 3.6f), FLinearColor(0.78f, 0.71f, 0.59f), true);
    AddBlock(CubeMesh, FVector(-250.0f, 650.0f, 200.0f), FVector(7.0f, 3.0f, 4.0f), FLinearColor(0.69f, 0.62f, 0.51f), true);
    AddBlock(CubeMesh, FVector(-900.0f, 650.0f, 260.0f), FVector(5.0f, 3.5f, 5.2f), FLinearColor(0.76f, 0.68f, 0.56f), true);

    // Promenade and raised game-only diving platform approach.
    AddBlock(CubeMesh, FVector(250.0f, 0.0f, 5.0f), FVector(7.0f, 6.0f, 0.25f), FLinearColor(0.78f, 0.73f, 0.64f), true);

    // Simple palm-like silhouettes for scale and composition.
    for (int32 Index = 0; Index < 5; ++Index)
    {
        const float Y = -520.0f + (Index * 260.0f);
        AddBlock(CylinderMesh, FVector(-50.0f, Y, 170.0f), FVector(0.22f, 0.22f, 3.4f), FLinearColor(0.28f, 0.20f, 0.12f), true);
        AddBlock(SphereMesh, FVector(-50.0f, Y, 360.0f), FVector(1.5f, 1.5f, 0.55f), FLinearColor(0.12f, 0.30f, 0.16f), false);
    }

    const FTransform PlatformTransform(FRotator(0.0f, 0.0f, 0.0f), FVector(250.0f, 0.0f, 55.0f));
    GetWorld()->SpawnActor<AZanziFlipDivePlatform>(AZanziFlipDivePlatform::StaticClass(), PlatformTransform);
    const FTransform WaterTransform(FRotator::ZeroRotator, FVector(1100.0f, 0.0f, -170.0f));
    GetWorld()->SpawnActor<AZanziFlipWaterZone>(AZanziFlipWaterZone::StaticClass(), WaterTransform);
    const FTransform CollectibleTransform(FRotator::ZeroRotator, FVector(420.0f, 430.0f, 90.0f));
    GetWorld()->SpawnActor<AZanziFlipCollectible>(AZanziFlipCollectible::StaticClass(), CollectibleTransform);

    const FTransform StartTransform(FRotator(0.0f, 0.0f, 0.0f), FVector(-650.0f, 0.0f, 120.0f));
    GetWorld()->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), StartTransform);
}
