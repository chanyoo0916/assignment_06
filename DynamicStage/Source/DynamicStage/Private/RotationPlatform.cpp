#include "RotationPlatform.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "TimerManager.h"

ARotationPlatform::ARotationPlatform()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	RotationSpeed = 90.0f;
	RotationAxis = ERotationAxis::Z;
}

void ARotationPlatform::BeginPlay()
{
	Super::BeginPlay();

	GetWorld()->GetTimerManager().SetTimer(
		RotationTimerHandle,
		this,
		&ARotationPlatform::HandleRotation,
		TimerInterval,
		true
	);
}

void ARotationPlatform::HandleRotation()
{
	if (FMath::IsNearlyZero(RotationSpeed)) return;

	FRotator RotationDelta = FRotator::ZeroRotator;

	switch (RotationAxis)
	{
	case ERotationAxis::X:
		RotationDelta.Pitch = RotationSpeed * TimerInterval;
		break;
	case ERotationAxis::Y:
		RotationDelta.Roll = RotationSpeed * TimerInterval;
		break;
	case ERotationAxis::Z:
		RotationDelta.Yaw = RotationSpeed * TimerInterval;
		break;
	}

	AddActorLocalRotation(RotationDelta);
}

void ARotationPlatform::ResetActorPosition()
{
	SetActorLocation(FVector::ZeroVector);
}

float ARotationPlatform::GetRotationSpeed() const
{
	return RotationSpeed;
}