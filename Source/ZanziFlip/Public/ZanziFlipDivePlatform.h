#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ZanziFlipDivePlatform.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USceneComponent;
class UPrimitiveComponent;
class AZanziFlipCharacter;

UCLASS()
class ZANZIFLIP_API AZanziFlipDivePlatform : public AActor
{
    GENERATED_BODY()

public:
    AZanziFlipDivePlatform();
    FVector GetDiveDirection() const;

protected:
    UPROPERTY(VisibleAnywhere, Category="Platform")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="Platform")
    TObjectPtr<UStaticMeshComponent> PlatformMesh;

    UPROPERTY(VisibleAnywhere, Category="Platform")
    TObjectPtr<UBoxComponent> InteractionVolume;

    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandleEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
