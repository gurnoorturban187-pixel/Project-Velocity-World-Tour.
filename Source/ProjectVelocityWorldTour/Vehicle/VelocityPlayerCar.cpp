#include "VelocityPlayerCar.h"

#include "Camera/CameraComponent.h"
#include "ChaosVehicleMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"

AVelocityPlayerCar::AVelocityPlayerCar()
{
    PrimaryActorTick.bCanEverTick = false;

    ChaseBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("ChaseBoom"));
    ChaseBoom->SetupAttachment(GetRootComponent());
    ChaseBoom->bUsePawnControlRotation = false;
    ChaseBoom->bDoCollisionTest = true;
    ChaseBoom->bEnableCameraLag = true;
    ChaseBoom->bEnableCameraRotationLag = true;
    ChaseBoom->CameraRotationLagSpeed = 7.0f;

    ChaseCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ChaseCamera"));
    ChaseCamera->SetupAttachment(ChaseBoom, USpringArmComponent::SocketName);
    ChaseCamera->bUsePawnControlRotation = false;
}

void AVelocityPlayerCar::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    // Apply editable Blueprint defaults in the editor as well as at runtime.
    if (ChaseBoom)
    {
        ChaseBoom->TargetArmLength = FMath::Max(100.0f, CameraDistance);
        ChaseBoom->CameraLagSpeed = FMath::Max(0.0f, CameraLagSpeed);
        ChaseBoom->SetRelativeLocation(FVector(0.0f, 0.0f, CameraHeight));
        ChaseBoom->SetRelativeRotation(FRotator(CameraPitch, 0.0f, 0.0f));
    }
}

void AVelocityPlayerCar::PawnClientRestart()
{
    Super::PawnClientRestart();

    // Possession may happen after BeginPlay, so install the local mapping here.
    AddDrivingMappingContext();
}

void AVelocityPlayerCar::AddDrivingMappingContext()
{
    if (!DrivingMappingContext)
    {
        UE_LOG(LogTemp, Warning, TEXT("VelocityPlayerCar: DrivingMappingContext is not assigned."));
        return;
    }

    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC)
    {
        return;
    }

    ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
    if (!LocalPlayer)
    {
        return;
    }

    UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
        LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();

    if (InputSubsystem)
    {
        InputSubsystem->AddMappingContext(DrivingMappingContext, 0);
    }
}

void AVelocityPlayerCar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!EnhancedInput)
    {
        UE_LOG(LogTemp, Error, TEXT("VelocityPlayerCar requires an Enhanced Input component."));
        return;
    }

    if (ThrottleAction)
    {
        EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Triggered, this, &AVelocityPlayerCar::ApplyThrottle);
        EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Completed, this, &AVelocityPlayerCar::ApplyThrottle);
        EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Canceled, this, &AVelocityPlayerCar::ApplyThrottle);
    }

    if (BrakeAction)
    {
        EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Triggered, this, &AVelocityPlayerCar::ApplyBrake);
        EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Completed, this, &AVelocityPlayerCar::ApplyBrake);
        EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Canceled, this, &AVelocityPlayerCar::ApplyBrake);
    }

    if (SteeringAction)
    {
        EnhancedInput->BindAction(SteeringAction, ETriggerEvent::Triggered, this, &AVelocityPlayerCar::ApplySteering);
        EnhancedInput->BindAction(SteeringAction, ETriggerEvent::Completed, this, &AVelocityPlayerCar::ApplySteering);
        EnhancedInput->BindAction(SteeringAction, ETriggerEvent::Canceled, this, &AVelocityPlayerCar::ApplySteering);
    }

    if (HandbrakeAction)
    {
        EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Started, this, &AVelocityPlayerCar::ApplyHandbrake);
        EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Completed, this, &AVelocityPlayerCar::ApplyHandbrake);
        EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Canceled, this, &AVelocityPlayerCar::ApplyHandbrake);
    }
}

void AVelocityPlayerCar::ApplyThrottle(const FInputActionValue& Value)
{
    if (UChaosVehicleMovementComponent* Movement = GetVehicleMovementComponent())
    {
        Movement->SetThrottleInput(FMath::Clamp(Value.Get<float>(), 0.0f, 1.0f));
    }
}

void AVelocityPlayerCar::ApplyBrake(const FInputActionValue& Value)
{
    if (UChaosVehicleMovementComponent* Movement = GetVehicleMovementComponent())
    {
        Movement->SetBrakeInput(FMath::Clamp(Value.Get<float>(), 0.0f, 1.0f));
    }
}

void AVelocityPlayerCar::ApplySteering(const FInputActionValue& Value)
{
    if (UChaosVehicleMovementComponent* Movement = GetVehicleMovementComponent())
    {
        Movement->SetSteeringInput(FMath::Clamp(Value.Get<float>(), -1.0f, 1.0f));
    }
}

void AVelocityPlayerCar::ApplyHandbrake(const FInputActionValue& Value)
{
    if (UChaosVehicleMovementComponent* Movement = GetVehicleMovementComponent())
    {
        Movement->SetHandbrakeInput(Value.Get<bool>());
    }
}
