#include "ZanziFlipGameMode.h"
#include "ZanziFlipCharacter.h"
#include "ZanziFlipPlayerState.h"
#include "ZanziFlipHUD.h"
#include "ZanziFlipPlayerController.h"
#include "ZanziFlipPrototypeEnvironment.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

AZanziFlipGameMode::AZanziFlipGameMode()
{
    DefaultPawnClass = AZanziFlipCharacter::StaticClass();
    PlayerControllerClass = AZanziFlipPlayerController::StaticClass();
    PlayerStateClass = AZanziFlipPlayerState::StaticClass();
    HUDClass = AZanziFlipHUD::StaticClass();
}

void AZanziFlipGameMode::StartPlay()
{
    Super::StartPlay();
    if (GetWorld())
    {
        GetWorld()->SpawnActor<AZanziFlipPrototypeEnvironment>(AZanziFlipPrototypeEnvironment::StaticClass(), FTransform::Identity);
        for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
        {
            if (APlayerController* PC = It->Get())
            {
                if (!PC->GetPawn()) RestartPlayer(PC);
            }
        }
    }
}
