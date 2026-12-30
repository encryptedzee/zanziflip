#include "ZanziFlipHUD.h"
#include "ZanziFlipCharacter.h"
#include "ZanziFlipPlayerState.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"

void AZanziFlipHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !PlayerOwner) return;

    const UFont* Font = GEngine ? GEngine->GetMediumFont() : nullptr;
    if (!Font) return;

    Canvas->SetDrawColor(FColor(245, 238, 222, 255));
    Canvas->DrawText(Font, TEXT("ZANZIFLIP  |  FORODHANI PROTOTYPE"), 42.0f, 34.0f);
    Canvas->DrawText(Font, TEXT("WASD Move   SHIFT Sprint   E Dive   Q Trick   SPACE Jump"), 42.0f, 70.0f);

    if (const APawn* Pawn = PlayerOwner->GetPawn())
    {
        if (const AZanziFlipPlayerState* State = Pawn->GetPlayerState<AZanziFlipPlayerState>())
        {
            const FString Stats = FString::Printf(TEXT("Coins: %d    Reputation: %d    Last Dive: %d    Best Dive: %d"),
                State->Coins, State->Reputation, State->LastDiveScore, State->BestDiveScore);
            Canvas->DrawText(Font, Stats, 42.0f, 108.0f);
        }

        if (const AZanziFlipCharacter* Character = Cast<AZanziFlipCharacter>(Pawn))
        {
            FString Prompt;
            if (Character->bDiveReturnFailed)
            {
                Prompt = TEXT("Return failed. Press E to retry the return.");
            }
            else if (Character->bDiveRecovering)
            {
                Prompt = TEXT("Returning to the platform...");
            }
            else if (Character->bDiveActive)
            {
                Prompt = FString::Printf(TEXT("Dive in progress | Q: Trick (%d / %d)"),
                    Character->DiveTrickCount, FZanziFlipDiveAttempt::MaxTricks);
            }
            else
            {
                Prompt = Character->CanStartDive()
                    ? TEXT("Ready to dive. Press E to start.")
                    : TEXT("Explore the waterfront and approach the diving platform.");
            }
            Canvas->DrawText(Font, Prompt, 42.0f, 146.0f);
        }
    }
}
