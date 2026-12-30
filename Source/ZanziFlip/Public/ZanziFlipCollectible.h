#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ZanziFlipCollectible.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

UCLASS()
class ZANZIFLIP_API AZanziFlipCollectible : public AActor
{
    GENERATED_BODY()

public:
    AZanziFlipCollectible();

protected:
    UPROPERTY(VisibleAnywhere, Category="Collectible")
    TObjectPtr<USphereComponent> Trigger;

    UPROPERTY(VisibleAnywhere, Category="Collectible")
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(EditAnywhere, Category="Collectible")
    int32 CoinValue = 25;

    UFUNCTION()
    void HandleCollected(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);
};
