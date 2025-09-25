#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RotationPlatform.generated.h"

UENUM(BlueprintType)
enum class ERotationAxis : uint8
{
	X UMETA(DisplayName = "Pitch (X-axis)"),
	Y UMETA(DisplayName = "Roll (Y-axis)"),
	Z UMETA(DisplayName = "Yaw (Z-axis)")
};

UCLASS()
class DYNAMICSTAGE_API ARotationPlatform : public AActor
{
	GENERATED_BODY()

public:
	ARotationPlatform();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RotationPlatform|Components")
	USceneComponent* SceneRoot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RotationPlatform|Components")
	UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RotationPlatform|Properties")
	float RotationSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RotationPlatform|Properties")
	ERotationAxis RotationAxis;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RotationPlatform|Properties")
	float TimerInterval = 0.02f;

private:
	FTimerHandle RotationTimerHandle;

	UFUNCTION()
	void HandleRotation();

public:
	UFUNCTION(BlueprintCallable, Category = "RotationPlatform|Actions")
	void ResetActorPosition();

	UFUNCTION(BlueprintCallable, Category = "RotationPlatform|Properties")
	float GetRotationSpeed() const;
};