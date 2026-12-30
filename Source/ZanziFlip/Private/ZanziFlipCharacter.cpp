#include "ZanziFlipCharacter.h"
#include "ZanziFlipDivePlatform.h"
#include "ZanziFlipPlayerState.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "TimerManager.h"
#include "Engine/World.h"

AZanziFlipCharacter::AZanziFlipCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 560.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = 420.0f;
    GetCharacterMovement()->JumpZVelocity = 520.0f;
    GetCharacterMovement()->AirControl = 0.45f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 65.0f));

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    // Temporary visible silhouette until a rigged, authored character is added.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> ShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

    BodyPlaceholder = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyPlaceholder"));
    BodyPlaceholder->SetupAttachment(RootComponent);
    if (CylinderMesh.Succeeded()) BodyPlaceholder->SetStaticMesh(CylinderMesh.Object);
    BodyPlaceholder->SetRelativeLocation(FVector(0.0f, 0.0f, -2.0f));
    BodyPlaceholder->SetRelativeScale3D(FVector(0.30f, 0.30f, 0.72f));
    BodyPlaceholder->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    HeadPlaceholder = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadPlaceholder"));
    HeadPlaceholder->SetupAttachment(RootComponent);
    if (SphereMesh.Succeeded()) HeadPlaceholder->SetStaticMesh(SphereMesh.Object);
    HeadPlaceholder->SetRelativeLocation(FVector(0.0f, 0.0f, 65.0f));
    HeadPlaceholder->SetRelativeScale3D(FVector(0.23f, 0.23f, 0.23f));
    HeadPlaceholder->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    if (ShapeMaterial.Succeeded())
    {
        UMaterialInstanceDynamic* BodyMaterial = UMaterialInstanceDynamic::Create(ShapeMaterial.Object, this);
        BodyMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.20f, 0.27f, 0.31f));
        BodyPlaceholder->SetMaterial(0, BodyMaterial);
        UMaterialInstanceDynamic* HeadMaterial = UMaterialInstanceDynamic::Create(ShapeMaterial.Object, this);
        HeadMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.45f, 0.29f, 0.21f));
        HeadPlaceholder->SetMaterial(0, HeadMaterial);
    }
}

void AZanziFlipCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AZanziFlipCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AZanziFlipCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AZanziFlipCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AZanziFlipCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &AZanziFlipCharacter::TryJump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AZanziFlipCharacter::TryStartDive);
    PlayerInputComponent->BindAction(TEXT("DiveTrick"), IE_Pressed, this, &AZanziFlipCharacter::PerformDiveTrick);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AZanziFlipCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AZanziFlipCharacter::StopSprint);
}

void AZanziFlipCharacter::MoveForward(float Value)
{
    if (Controller && DiveAttempt.IsReady() && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AZanziFlipCharacter::MoveRight(float Value)
{
    if (Controller && DiveAttempt.IsReady() && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AZanziFlipCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void AZanziFlipCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void AZanziFlipCharacter::StartSprint()
{
    if (DiveAttempt.IsReady()) GetCharacterMovement()->MaxWalkSpeed = 620.0f;
}

void AZanziFlipCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = 420.0f;
}

void AZanziFlipCharacter::SetNearbyDivePlatform(AZanziFlipDivePlatform* Platform)
{
    NearbyDivePlatform = Platform;
}

void AZanziFlipCharacter::ClearNearbyDivePlatform(AZanziFlipDivePlatform* Platform)
{
    if (NearbyDivePlatform == Platform) NearbyDivePlatform = nullptr;
}

bool AZanziFlipCharacter::CanStartDive() const
{
    return DiveAttempt.IsReady() && IsValid(NearbyDivePlatform.Get())
        && GetCharacterMovement()->IsMovingOnGround();
}

void AZanziFlipCharacter::TryJump()
{
    if (DiveAttempt.IsReady()) Jump();
}

void AZanziFlipCharacter::RefreshDiveState()
{
    bDiveActive = DiveAttempt.IsDiving();
    bDiveRecovering = DiveAttempt.IsRecovering();
    DiveTrickCount = DiveAttempt.GetTrickCount();
}

void AZanziFlipCharacter::TryStartDive()
{
    if (DiveAttempt.IsRecovering())
    {
        // E retries a failed return; it never starts or rewards another dive here.
        if (bDiveReturnFailed) ResetAfterDive();
        return;
    }

    if (!DiveAttempt.TryStart(IsValid(NearbyDivePlatform.Get()),
        GetCharacterMovement()->IsMovingOnGround())) return;

    RefreshDiveState();
    StopJumping();
    ConsumeMovementInputVector();
    DiveReturnTransform = GetActorTransform();
    SetActorRotation(NearbyDivePlatform->GetDiveDirection().Rotation());
    GetCharacterMovement()->MaxWalkSpeed = 420.0f;
    LaunchCharacter((NearbyDivePlatform->GetDiveDirection() * 680.0f) + FVector(0.0f, 0.0f, 900.0f), true, true);

    GetWorldTimerManager().SetTimer(DiveTimeoutHandle, this, &AZanziFlipCharacter::HandleDiveTimeout, 7.0f, false);
}

void AZanziFlipCharacter::PerformDiveTrick()
{
    if (DiveAttempt.TryAddTrick(GetCharacterMovement()->IsFalling())) RefreshDiveState();
}

void AZanziFlipCharacter::NotifyWaterEntry()
{
    CompleteDive(true);
}

void AZanziFlipCharacter::Landed(const FHitResult& Hit)
{
    Super::Landed(Hit);
    CompleteDive(false);
}

void AZanziFlipCharacter::HandleDiveTimeout()
{
    CompleteDive(false);
}

void AZanziFlipCharacter::CompleteDive(bool bCleanEntry)
{
    int Score = 0;
    if (!DiveAttempt.TryFinish(bCleanEntry, Score)) return;
    RefreshDiveState();
    GetWorldTimerManager().ClearTimer(DiveTimeoutHandle);

    // Preserve the documented prototype attempt/trick/clean-entry scoring.
    if (AZanziFlipPlayerState* ZanziState = GetPlayerState<AZanziFlipPlayerState>())
    {
        ZanziState->RecordDive(Score);
    }

    StopJumping();
    ConsumeMovementInputVector();
    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->ClearAccumulatedForces();
    GetCharacterMovement()->DisableMovement();
    GetWorldTimerManager().SetTimer(DiveResetHandle, this, &AZanziFlipCharacter::ResetAfterDive, 1.8f, false);
}

void AZanziFlipCharacter::ResetAfterDive()
{
    if (!DiveAttempt.IsRecovering()) return;

    bDiveReturnFailed = false;
    StopJumping();
    ConsumeMovementInputVector();
    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->ClearAccumulatedForces();
    const bool bReturned = SetActorTransform(DiveReturnTransform, false, nullptr, ETeleportType::TeleportPhysics);
    if (!bReturned)
    {
        // Stay locked and allow an explicit E retry instead of silently starting another dive.
        bDiveReturnFailed = true;
        UE_LOG(LogTemp, Error, TEXT("ZanziFlip dive recovery could not restore the saved transform."));
        return;
    }

    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    GetCharacterMovement()->MaxWalkSpeed = 420.0f;
    DiveAttempt.FinishRecovery(true);
    RefreshDiveState();
}

void AZanziFlipCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(DiveTimeoutHandle);
        World->GetTimerManager().ClearTimer(DiveResetHandle);
    }
    Super::EndPlay(EndPlayReason);
}
