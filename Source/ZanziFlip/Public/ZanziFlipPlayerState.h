#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "ZanziFlipPlayerState.generated.h"

UCLASS()
class ZANZIFLIP_API AZanziFlipPlayerState : public APlayerState
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category="Progression")
    int32 Coins = 0;

    UPROPERTY(BlueprintReadOnly, Category="Progression")
    int32 Reputation = 0;

    UPROPERTY(BlueprintReadOnly, Category="Diving")
    int32 BestDiveScore = 0;

    UPROPERTY(BlueprintReadOnly, Category="Diving")
    int32 LastDiveScore = 0;

    UFUNCTION(BlueprintCallable, Category="Progression")
    void AddCoins(int32 Amount);

    UFUNCTION(BlueprintCallable, Category="Diving")
    void RecordDive(int32 Score);
};
