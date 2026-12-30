#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ZanziFlipPlayerController.generated.h"

UCLASS()
class ZANZIFLIP_API AZanziFlipPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AZanziFlipPlayerController();

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

private:
    void SetGraphicsLow();
    void SetGraphicsMedium();
    void SetGraphicsHigh();
    void SetGraphicsEpic();
    void ApplyGraphicsPreset(int32 QualityLevel);
};
