#include "VelocityPlayerCar.h"

#include "Camera/CameraComponent.h"
#include "ChaosVehicleMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"

AVelocityPlayerCar::AVelocityPlayerCar()
{
    PrimaryActorTick.bCanEverTick = false;

    ChaseBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("ChaseBoom"));
    ChaseBoom->SetupAttachment(GetRootComponent());
    ChaseBoom->TargetArmLength = CameraDistance;
    ChaseBoom->bUsePawnControlRotation = false;
    ChaseBoom->bDoCollisionTest = true;
    ChaseBoom->bEnableCameraLag = true;
    ChaseBoom->CameraLagSpeed = CameraLagSpeed;
    ChaseBoom->bEnableCameraRotationLag = true;
    ChaseBoom->CameraRotationLagSpeed = 7.0f;
    ChaseBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 135.0f));
    ChaseBoom->SetRelativeRotation(FRotator(-9.0f, 0.0f, 0.0f));

    ChaseCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ChaseCamera"));
    ChaseCamera->SetupAttachment(ChaseBoom, USpringArmComponent::SocketName);
    ChaseCamera->bUsePawnControlRotation = false;
}

void AVelocityPlayerCar::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
                LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (DrivingMappingContext)
                {
                    InputSubsystem->AddMappingContext(DrivingMappingContext, 0);
                }
            }
        }
    }
}

void AVelocityPlayerCar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!EnhancedInput)
    {
        UE_LOG(LogTemp, Error, TEXT("VelocityPlayerCar requires Enhanced Input."));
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
    GetVehicleMovementComponent()->SetThrottleInput(Value.Get<float>());
}

void AVelocityPlayerCar::ApplyBrake(const FInputActionValue& Value)
{
    GetVehicleMovementComponent()->SetBrakeInput(Value.Get<float>());
}

void AVelocityPlayerCar::ApplySteering(const FInputActionValue& Value)
{
    GetVehicleMovementComponent()->SetSteeringInput(Value.Get<float>());
}

void AVelocityPlayerCar::ApplyHandbrake(const FInputActionValue& Value)
{
    GetVehicleMovementComponent()->SetHandbrakeInput(Value.Get<bool>());
}
