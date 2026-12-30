#include "ZanziFlipPlayerController.h"
#include "GameFramework/GameUserSettings.h"
#include "InputCoreTypes.h"

AZanziFlipPlayerController::AZanziFlipPlayerController()
{
    bShowMouseCursor = false;
    bEnableClickEvents = false;
    bEnableMouseOverEvents = false;
}

void AZanziFlipPlayerController::BeginPlay()
{
    Super::BeginPlay();
    SetInputMode(FInputModeGameOnly());
    bShowMouseCursor = false;
}

void AZanziFlipPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (!InputComponent) return;

    InputComponent->BindKey(EKeys::F1, IE_Pressed, this, &AZanziFlipPlayerController::SetGraphicsLow);
    InputComponent->BindKey(EKeys::F2, IE_Pressed, this, &AZanziFlipPlayerController::SetGraphicsMedium);
    InputComponent->BindKey(EKeys::F3, IE_Pressed, this, &AZanziFlipPlayerController::SetGraphicsHigh);
    InputComponent->BindKey(EKeys::F4, IE_Pressed, this, &AZanziFlipPlayerController::SetGraphicsEpic);
}

void AZanziFlipPlayerController::SetGraphicsLow() { ApplyGraphicsPreset(0); }
void AZanziFlipPlayerController::SetGraphicsMedium() { ApplyGraphicsPreset(1); }
void AZanziFlipPlayerController::SetGraphicsHigh() { ApplyGraphicsPreset(2); }
void AZanziFlipPlayerController::SetGraphicsEpic() { ApplyGraphicsPreset(3); }

void AZanziFlipPlayerController::ApplyGraphicsPreset(int32 QualityLevel)
{
    if (UGameUserSettings* Settings = UGameUserSettings::GetGameUserSettings())
    {
        Settings->SetOverallScalabilityLevel(FMath::Clamp(QualityLevel, 0, 3));
        Settings->ApplySettings(false);
        Settings->SaveSettings();
    }
}
