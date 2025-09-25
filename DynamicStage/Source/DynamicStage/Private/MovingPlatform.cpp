#include "MovingPlatform.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "TimerManager.h"

AMovingPlatform::AMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	MoveSpeed = 200.0f;
	MaxRange = 500.0f;
	MoveDirection = 1;
}

void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();

	if (bUseRandomMovement)
	{
		MoveSpeed = FMath::RandRange(150.0f, 300.0f);
		MaxRange = FMath::RandRange(300.0f, 600.0f);
		MoveDirection = FMath::RandBool() ? 1 : -1;
	}

	GetWorld()->GetTimerManager().SetTimer(
		MovementTimerHandle,
		this,
		&AMovingPlatform::HandleMovement,
		TimerInterval,
		true
	);
}

void AMovingPlatform::HandleMovement()
{
	FVector CurrentLocation = GetActorLocation();
	FVector MoveStep = MoveAxis.GetSafeNormal() * MoveSpeed * TimerInterval * MoveDirection;
	CurrentLocation += MoveStep;

	float DistanceFromStart = FVector::DotProduct(CurrentLocation - StartLocation, MoveAxis.GetSafeNormal());

	if (FMath::Abs(DistanceFromStart) >= MaxRange)
	{
		float Overshoot = FMath::Abs(DistanceFromStart) - MaxRange;

		if (bStopAtEnd)
		{
			CurrentLocation = StartLocation + MoveAxis.GetSafeNormal() * FMath::Sign(DistanceFromStart) * MaxRange;
			SetActorLocation(CurrentLocation);
			GetWorld()->GetTimerManager().ClearTimer(MovementTimerHandle);
			return;
		}

		if (bLoopMovement)
		{
			MoveDirection *= -1;
			CurrentLocation = StartLocation + MoveAxis.GetSafeNormal() * (FMath::Sign(DistanceFromStart) * MaxRange - Overshoot);
		}
		else
		{
			CurrentLocation = StartLocation + MoveAxis.GetSafeNormal() * FMath::Sign(DistanceFromStart) * MaxRange;
		}
	}

	SetActorLocation(CurrentLocation);
}