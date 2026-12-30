#include "ZanziFlipPlayerState.h"

void AZanziFlipPlayerState::AddCoins(int32 Amount)
{
    Coins = FMath::Max(0, Coins + Amount);
}

void AZanziFlipPlayerState::RecordDive(int32 Score)
{
    LastDiveScore = FMath::Max(0, Score);
    BestDiveScore = FMath::Max(BestDiveScore, LastDiveScore);
    AddCoins(FMath::Max(1, LastDiveScore / 100));
    if (LastDiveScore >= 500)
    {
        Reputation += 1;
    }
}
