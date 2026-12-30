#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ZanziFlipWaterZone.generated.h"

class UBoxComponent;
class UPrimitiveComponent;

UCLASS()
class ZANZIFLIP_API AZanziFlipWaterZone : public AActor
{
    GENERATED_BODY()

public:
    AZanziFlipWaterZone();

protected:
    UPROPERTY(VisibleAnywhere, Category="Water")
    TObjectPtr<UBoxComponent> WaterVolume;

    UFUNCTION()
    void HandleWaterEntry(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);
};
