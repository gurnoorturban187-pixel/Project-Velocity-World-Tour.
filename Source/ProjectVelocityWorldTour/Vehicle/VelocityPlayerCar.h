#pragma once

#include "CoreMinimal.h"
#include "ChaosWheeledVehiclePawn.h"
#include "VelocityPlayerCar.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/**
 * Player-controlled Chaos wheeled vehicle.
 *
 * Assign a compatible vehicle skeletal mesh, wheel classes, movement tuning,
 * and Enhanced Input assets in a Blueprint child before using this pawn.
 */
UCLASS(Blueprintable)
class PROJECTVELOCITYWORLDTOUR_API AVelocityPlayerCar : public AChaosWheeledVehiclePawn
{
    GENERATED_BODY()

public:
    AVelocityPlayerCar();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void PawnClientRestart() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Camera")
    TObjectPtr<USpringArmComponent> ChaseBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Camera")
    TObjectPtr<UCameraComponent> ChaseCamera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Input")
    TObjectPtr<UInputMappingContext> DrivingMappingContext;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Input")
    TObjectPtr<UInputAction> ThrottleAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Input")
    TObjectPtr<UInputAction> BrakeAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Input")
    TObjectPtr<UInputAction> SteeringAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Input")
    TObjectPtr<UInputAction> HandbrakeAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Camera", meta = (ClampMin = "0.0"))
    float CameraLagSpeed = 5.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Camera", meta = (ClampMin = "100.0"))
    float CameraDistance = 650.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Camera")
    float CameraHeight = 135.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Camera")
    float CameraPitch = -9.0f;

private:
    void AddDrivingMappingContext();

    void ApplyThrottle(const FInputActionValue& Value);
    void ApplyBrake(const FInputActionValue& Value);
    void ApplySteering(const FInputActionValue& Value);
    void ApplyHandbrake(const FInputActionValue& Value);
};
