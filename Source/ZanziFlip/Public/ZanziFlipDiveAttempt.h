#pragma once

// Engine-independent rules used by the character and the lightweight C++ tests.
// Keep placeholder scoring aligned with Documentation/GAME_DESIGN_DOCUMENT.md.
class FZanziFlipDiveAttempt
{
public:
    enum class EPhase { Ready, Diving, Recovering };
    static constexpr int MaxTricks = 5;

    bool IsReady() const { return Phase == EPhase::Ready; }
    bool IsDiving() const { return Phase == EPhase::Diving; }
    bool IsRecovering() const { return Phase == EPhase::Recovering; }
    int GetTrickCount() const { return TrickCount; }

    bool TryStart(bool bNearPlatform, bool bGrounded)
    {
        if (!IsReady() || !bNearPlatform || !bGrounded) return false;
        Phase = EPhase::Diving;
        TrickCount = 0;
        return true;
    }

    bool TryAddTrick(bool bAirborne)
    {
        if (!IsDiving() || !bAirborne || TrickCount >= MaxTricks) return false;
        ++TrickCount;
        return true;
    }

    bool TryFinish(bool bCleanEntry, int& OutScore)
    {
        OutScore = 0;
        if (!IsDiving()) return false;
        // Transition before the caller awards anything: duplicate callbacks do not pay twice.
        Phase = EPhase::Recovering;
        OutScore = 250 + (TrickCount * 150) + (bCleanEntry ? 300 : 0);
        return true;
    }

    bool FinishRecovery(bool bReturnedSuccessfully)
    {
        if (!IsRecovering() || !bReturnedSuccessfully) return false;
        Phase = EPhase::Ready;
        return true;
    }

private:
    EPhase Phase = EPhase::Ready;
    int TrickCount = 0;
};
