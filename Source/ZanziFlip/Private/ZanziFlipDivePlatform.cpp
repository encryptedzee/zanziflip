#include "ZanziFlipDivePlatform.h"
#include "ZanziFlipCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AZanziFlipDivePlatform::AZanziFlipDivePlatform()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    RootComponent = SceneRoot;

    PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
    PlatformMesh->SetupAttachment(SceneRoot);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded()) PlatformMesh->SetStaticMesh(CubeMesh.Object);
    PlatformMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 35.0f));
    PlatformMesh->SetRelativeScale3D(FVector(2.2f, 1.6f, 0.7f));

    InteractionVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionVolume"));
    InteractionVolume->SetupAttachment(SceneRoot);
    InteractionVolume->SetBoxExtent(FVector(230.0f, 190.0f, 170.0f));
    InteractionVolume->SetRelativeLocation(FVector(0.0f, 0.0f, 115.0f));
    InteractionVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    InteractionVolume->OnComponentBeginOverlap.AddDynamic(this, &AZanziFlipDivePlatform::HandleBeginOverlap);
    InteractionVolume->OnComponentEndOverlap.AddDynamic(this, &AZanziFlipDivePlatform::HandleEndOverlap);
}

FVector AZanziFlipDivePlatform::GetDiveDirection() const
{
    return GetActorForwardVector();
}

void AZanziFlipDivePlatform::HandleBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (AZanziFlipCharacter* Character = Cast<AZanziFlipCharacter>(OtherActor))
    {
        Character->SetNearbyDivePlatform(this);
    }
}

void AZanziFlipDivePlatform::HandleEndOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32)
{
    if (AZanziFlipCharacter* Character = Cast<AZanziFlipCharacter>(OtherActor))
    {
        Character->ClearNearbyDivePlatform(this);
    }
}
