#pragma once

#include "CoreMinimal.h"
#include "ChaosWheeledVehiclePawn.h"
#include "VelocityPlayerCar.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;

/**
 * Player-controlled Chaos vehicle foundation.
 * Assign the vehicle mesh, wheel setup and Enhanced Input assets in a Blueprint child.
 */
UCLASS()
class PROJECTVELOCITYWORLDTOUR_API AVelocityPlayerCar : public AChaosWheeledVehiclePawn
{
    GENERATED_BODY()

public:
    AVelocityPlayerCar();

protected:
    virtual void BeginPlay() override;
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

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Camera", meta = (ClampMin = "0.0"))
    float CameraDistance = 650.0f;

private:
    void ApplyThrottle(const struct FInputActionValue& Value);
    void ApplyBrake(const struct FInputActionValue& Value);
    void ApplySteering(const struct FInputActionValue& Value);
    void ApplyHandbrake(const struct FInputActionValue& Value);
};
