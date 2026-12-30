#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ZanziFlipHUD.generated.h"

UCLASS()
class ZANZIFLIP_API AZanziFlipHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
