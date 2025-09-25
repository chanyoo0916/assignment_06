#include "PuzzlePiece.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Components/TimelineComponent.h"

APuzzlePiece::APuzzlePiece()
{
    PrimaryActorTick.bCanEverTick = false;

    RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
    RootComponent = RootScene;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(RootScene);

    MoveTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("MoveTimeline"));
}

void APuzzlePiece::BeginPlay()
{
    Super::BeginPlay();

    if (MoveTimeline && MoveCurve)
    {
        FOnTimelineFloat Progress;
        Progress.BindUFunction(this, FName("HandleProgress"));
        MoveTimeline->AddInterpFloat(MoveCurve, Progress);

        FOnTimelineEvent Finished;
        Finished.BindUFunction(this, FName("HandleFinished"));
        MoveTimeline->SetTimelineFinishedFunc(Finished);

        MoveTimeline->PlayFromStart();
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Timeline or Curve is missing on %s"), *GetName());
    }
}

void APuzzlePiece::HandleProgress(float Value)
{
    FVector NewLocation = FMath::Lerp(StartLocation, TargetLocation, Value);
    SetActorLocation(NewLocation);

    FRotator NewRotation = FMath::Lerp(StartRotation, TargetRotation, Value);
    SetActorRotation(NewRotation);
}

void APuzzlePiece::HandleFinished()
{
    SetActorRotation(TargetRotation);
    bRotationFixed = true;
}