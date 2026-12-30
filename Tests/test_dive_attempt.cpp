#include "ZanziFlipDiveAttempt.h"
#include <iostream>
#include <stdexcept>
#include <string>

#define CHECK(expression) do { if (!(expression)) throw std::runtime_error( \
    std::string("Check failed: ") + #expression + " at line " + std::to_string(__LINE__)); } while (false)

int main()
{
    int Passed = 0;
    const auto Test = [&Passed](const char* Name, auto Body)
    {
        Body();
        ++Passed;
        std::cout << "PASS: " << Name << '\n';
    };
    try
    {
        Test("new attempt is ready", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.IsReady()); CHECK(!A.IsDiving()); CHECK(!A.IsRecovering());
            CHECK(A.GetTrickCount() == 0);
        });
        Test("starting requires platform and ground", [] {
            FZanziFlipDiveAttempt A;
            CHECK(!A.TryStart(false, false)); CHECK(!A.TryStart(false, true));
            CHECK(!A.TryStart(true, false)); CHECK(A.IsReady());
            CHECK(A.TryStart(true, true)); CHECK(A.IsDiving());
        });
        Test("idle tricks and completion are ignored", [] {
            FZanziFlipDiveAttempt A;
            int Score = 999;
            CHECK(!A.TryAddTrick(true)); CHECK(!A.TryFinish(true, Score));
            CHECK(Score == 0); CHECK(A.IsReady());
        });
        Test("starting again cannot reset an active attempt", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.TryStart(true, true)); CHECK(A.TryAddTrick(true));
            CHECK(!A.TryStart(true, true)); CHECK(A.GetTrickCount() == 1);
        });
        Test("tricks require airborne movement", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.TryStart(true, true)); CHECK(!A.TryAddTrick(false));
            CHECK(A.GetTrickCount() == 0); CHECK(A.TryAddTrick(true));
        });
        Test("trick inputs cap at five", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.TryStart(true, true));
            for (int I = 0; I < FZanziFlipDiveAttempt::MaxTricks; ++I) CHECK(A.TryAddTrick(true));
            for (int I = 0; I < 100; ++I) CHECK(!A.TryAddTrick(true));
            CHECK(A.GetTrickCount() == 5);
        });
        Test("all twelve documented scoring combinations", [] {
            for (int Clean = 0; Clean <= 1; ++Clean)
                for (int Tricks = 0; Tricks <= 5; ++Tricks)
                {
                    FZanziFlipDiveAttempt A;
                    CHECK(A.TryStart(true, true));
                    for (int I = 0; I < Tricks; ++I) CHECK(A.TryAddTrick(true));
                    int Score = 0;
                    CHECK(A.TryFinish(Clean != 0, Score));
                    CHECK(Score == 250 + Tricks * 150 + Clean * 300);
                    CHECK(A.IsRecovering());
                }
        });
        Test("duplicate completion cannot award twice", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.TryStart(true, true));
            int Score = 0;
            CHECK(A.TryFinish(true, Score)); CHECK(Score == 550);
            CHECK(!A.TryFinish(true, Score)); CHECK(Score == 0);
            CHECK(!A.TryFinish(false, Score)); CHECK(Score == 0);
        });
        Test("land or timeout then water is still one completion", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.TryStart(true, true));
            int Score = 0;
            CHECK(A.TryFinish(false, Score)); CHECK(Score == 250);
            CHECK(!A.TryFinish(true, Score)); CHECK(Score == 0);
        });
        Test("recovery blocks launch and tricks", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.TryStart(true, true));
            int Score = 0;
            CHECK(A.TryFinish(true, Score));
            CHECK(!A.IsReady()); CHECK(!A.IsDiving()); CHECK(A.IsRecovering());
            CHECK(!A.TryStart(true, true)); CHECK(!A.TryAddTrick(true));
        });
        Test("recovery cannot complete from ready or diving", [] {
            FZanziFlipDiveAttempt A;
            CHECK(!A.FinishRecovery(true)); CHECK(A.IsReady());
            CHECK(A.TryStart(true, true)); CHECK(!A.FinishRecovery(true));
            CHECK(A.IsDiving());
        });
        Test("failed return keeps recovery locked", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.TryStart(true, true));
            int Score = 0;
            CHECK(A.TryFinish(true, Score)); CHECK(!A.FinishRecovery(false));
            CHECK(A.IsRecovering()); CHECK(!A.TryStart(true, true));
            CHECK(A.FinishRecovery(true)); CHECK(A.IsReady());
        });
        Test("replay resets trick count", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.TryStart(true, true)); CHECK(A.TryAddTrick(true));
            int Score = 0;
            CHECK(A.TryFinish(true, Score)); CHECK(A.FinishRecovery(true));
            CHECK(A.TryStart(true, true)); CHECK(A.GetTrickCount() == 0);
            CHECK(A.TryFinish(true, Score)); CHECK(Score == 550);
        });
        Test("stale completion while ready is ignored", [] {
            FZanziFlipDiveAttempt A;
            CHECK(A.TryStart(true, true));
            int Score = 0;
            CHECK(A.TryFinish(true, Score)); CHECK(A.FinishRecovery(true));
            CHECK(!A.TryFinish(false, Score)); CHECK(Score == 0); CHECK(A.IsReady());
        });
        Test("one thousand consecutive replay cycles", [] {
            FZanziFlipDiveAttempt A;
            for (int Round = 0; Round < 1000; ++Round)
            {
                CHECK(A.TryStart(true, true)); CHECK(A.GetTrickCount() == 0);
                for (int I = 0; I < Round % 6; ++I) CHECK(A.TryAddTrick(true));
                int Score = 0;
                CHECK(A.TryFinish((Round % 2) == 0, Score));
                CHECK(Score == 250 + (Round % 6) * 150 + ((Round % 2) == 0 ? 300 : 0));
                CHECK(!A.TryStart(true, true)); CHECK(A.FinishRecovery(true));
                CHECK(A.IsReady());
            }
        });
    }
    catch (const std::exception& Error)
    {
        std::cerr << Error.what() << '\n';
        return 1;
    }
    std::cout << Passed << " test cases passed. Unreal integration was not compiled by this test.\n";
    return 0;
}
