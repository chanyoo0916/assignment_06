#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PuzzlePiece.generated.h"

class UTimelineComponent;
class UCurveFloat;

UCLASS()
class DYNAMICSTAGE_API APuzzlePiece : public AActor
{
    GENERATED_BODY()

public:
    APuzzlePiece();

protected:
    virtual void BeginPlay() override;

public:
    UPROPERTY(VisibleAnywhere)
    USceneComponent* RootScene;

    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* MeshComponent;

    UPROPERTY(EditAnywhere)
    FRotator TargetRotation = FRotator::ZeroRotator;

    UPROPERTY(EditAnywhere)
    UCurveFloat* MoveCurve;

    FVector StartLocation;
    FVector TargetLocation;
    FRotator StartRotation;

    UPROPERTY()
    UTimelineComponent* MoveTimeline;

    UFUNCTION()
    void HandleProgress(float Value);

    UFUNCTION()
    void HandleFinished();

    bool bRotationFixed = false;
};