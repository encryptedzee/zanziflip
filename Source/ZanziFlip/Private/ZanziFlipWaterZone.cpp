#include "ZanziFlipWaterZone.h"
#include "ZanziFlipCharacter.h"
#include "Components/BoxComponent.h"

AZanziFlipWaterZone::AZanziFlipWaterZone()
{
    PrimaryActorTick.bCanEverTick = false;
    WaterVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("WaterVolume"));
    RootComponent = WaterVolume;
    WaterVolume->SetBoxExtent(FVector(1000.0f, 900.0f, 260.0f));
    WaterVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    WaterVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    WaterVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    WaterVolume->OnComponentBeginOverlap.AddDynamic(this, &AZanziFlipWaterZone::HandleWaterEntry);
}

void AZanziFlipWaterZone::HandleWaterEntry(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (AZanziFlipCharacter* Character = Cast<AZanziFlipCharacter>(OtherActor))
    {
        Character->NotifyWaterEntry();
    }
}
