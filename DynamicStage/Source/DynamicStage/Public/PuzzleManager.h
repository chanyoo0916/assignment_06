#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PuzzleManager.generated.h"

class APuzzlePiece;
class UCurveFloat;
class UBoxComponent;

UCLASS()
class DYNAMICSTAGE_API APuzzleManager : public AActor
{
    GENERATED_BODY()

public:
    APuzzleManager();

protected:
    virtual void BeginPlay() override;

private:
    void SpawnNextPiece();

    UFUNCTION()
    void OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

public:
    UPROPERTY(VisibleAnywhere)
    USceneComponent* RootScene;

    UPROPERTY(EditAnywhere)
    TSubclassOf<APuzzlePiece> PuzzlePieceClass;

    UPROPERTY(EditAnywhere)
    FVector StartLocation = FVector::ZeroVector;

    UPROPERTY(EditAnywhere)
    FVector StepOffset = FVector(100.f, 0.f, 0.f);

    UPROPERTY(EditAnywhere)
    int32 NumPieces = 5;

    UPROPERTY(EditAnywhere)
    float TimeInterval = 0.5f;

    UPROPERTY(EditAnywhere)
    FRotator RotationMin = FRotator(-45.f, -45.f, -45.f);

    UPROPERTY(EditAnywhere)
    FRotator RotationMax = FRotator(45.f, 45.f, 45.f);

    UPROPERTY(VisibleAnywhere, Category = "Trigger")
    UBoxComponent* TriggerBox;

private:
    int32 CurrentSpawnIndex = 0;
    FTimerHandle SpawnTimerHandle;
    UCurveFloat* MoveCurveAsset = nullptr;
    bool bTriggered = false;
};