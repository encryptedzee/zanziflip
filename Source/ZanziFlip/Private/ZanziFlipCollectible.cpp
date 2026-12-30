#include "ZanziFlipCollectible.h"
#include "ZanziFlipCharacter.h"
#include "ZanziFlipPlayerState.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AZanziFlipCollectible::AZanziFlipCollectible()
{
    PrimaryActorTick.bCanEverTick = false;
    Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
    RootComponent = Trigger;
    Trigger->SetSphereRadius(90.0f);
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &AZanziFlipCollectible::HandleCollected);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereMesh.Succeeded()) Mesh->SetStaticMesh(SphereMesh.Object);
    Mesh->SetRelativeScale3D(FVector(0.35f));
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AZanziFlipCollectible::HandleCollected(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (AZanziFlipCharacter* Character = Cast<AZanziFlipCharacter>(OtherActor))
    {
        if (AZanziFlipPlayerState* ZanziState = Character->GetPlayerState<AZanziFlipPlayerState>())
        {
            ZanziState->AddCoins(CoinValue);
        }
        Destroy();
    }
}
