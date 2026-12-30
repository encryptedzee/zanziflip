#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ZanziFlipGameMode.generated.h"

UCLASS()
class ZANZIFLIP_API AZanziFlipGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AZanziFlipGameMode();
    virtual void StartPlay() override;
};
