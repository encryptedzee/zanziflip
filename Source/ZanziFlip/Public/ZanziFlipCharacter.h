#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "ZanziFlipCharacter.generated.h"

class UCameraComponent;
class UStaticMeshComponent;
class USpringArmComponent;
class AZanziFlipDivePlatform;

UCLASS()
class ZANZIFLIP_API AZanziFlipCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AZanziFlipCharacter();
    void SetNearbyDivePlatform(AZanziFlipDivePlatform* Platform);
    void ClearNearbyDivePlatform(AZanziFlipDivePlatform* Platform);
    void NotifyWaterEntry();

    UPROPERTY(BlueprintReadOnly, Category="Diving")
    bool bDiveActive = false;

    UPROPERTY(BlueprintReadOnly, Category="Diving")
    int32 DiveTrickCount = 0;

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Landed(const FHitResult& Hit) override;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, Category="Prototype Visual")
    TObjectPtr<UStaticMeshComponent> BodyPlaceholder;

    UPROPERTY(VisibleAnywhere, Category="Prototype Visual")
    TObjectPtr<UStaticMeshComponent> HeadPlaceholder;

    UPROPERTY()
    TObjectPtr<AZanziFlipDivePlatform> NearbyDivePlatform;

    FTransform DiveReturnTransform;
    FTimerHandle DiveTimeoutHandle;
    FTimerHandle DiveResetHandle;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartSprint();
    void StopSprint();
    void TryStartDive();
    void PerformDiveTrick();
    void CompleteDive(bool bCleanEntry);
    void ResetAfterDive();
    void HandleDiveTimeout();
};
