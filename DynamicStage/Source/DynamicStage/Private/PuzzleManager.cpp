#include "PuzzleManager.h"
#include "PuzzlePiece.h"
#include "Components/SceneComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "Curves/CurveFloat.h"

APuzzleManager::APuzzleManager()
{
    PrimaryActorTick.bCanEverTick = false;

    RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
    RootComponent = RootScene;

    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
    TriggerBox->SetupAttachment(RootComponent);
    TriggerBox->SetBoxExtent(FVector(100.f, 100.f, 100.f));
    TriggerBox->SetCollisionProfileName(TEXT("Trigger"));

    static ConstructorHelpers::FObjectFinder<UCurveFloat> Curve(TEXT("/Game/Curves/MoveCurve.MoveCurve"));
    if (Curve.Succeeded())
    {
        MoveCurveAsset = Curve.Object;
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load MoveCurve"));
    }
}

void APuzzleManager::BeginPlay()
{
    Super::BeginPlay();

    CurrentSpawnIndex = 0;

    if (TriggerBox)
    {
        TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &APuzzleManager::OnTriggerOverlap);
    }
}

void APuzzleManager::OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (bTriggered) return;

    if (OtherActor && OtherActor->ActorHasTag("Player")) // ¶Ç´Â Cast<ACharacter>(OtherActor)
    {
        bTriggered = true;
        CurrentSpawnIndex = 0;

        GetWorld()->GetTimerManager().SetTimer(
            SpawnTimerHandle,
            this,
            &APuzzleManager::SpawnNextPiece,
            TimeInterval,
            true
        );
    }
}

void APuzzleManager::SpawnNextPiece()
{
    if (CurrentSpawnIndex >= NumPieces) return;

    FVector TargetLocation = GetActorLocation() + StartLocation + StepOffset * CurrentSpawnIndex;
    FVector SpawnLocation = TargetLocation - FVector(0.f, 0.f, 200.f);

    FRotator InitialRotation = FRotator(
        FMath::RandRange(RotationMin.Pitch, RotationMax.Pitch),
        FMath::RandRange(RotationMin.Yaw, RotationMax.Yaw),
        FMath::RandRange(RotationMin.Roll, RotationMax.Roll)
    );

    FActorSpawnParameters SpawnParams;
    APuzzlePiece* Piece = GetWorld()->SpawnActor<APuzzlePiece>(PuzzlePieceClass, SpawnLocation, InitialRotation, SpawnParams);

    if (Piece)
    {
        Piece->StartLocation = SpawnLocation;
        Piece->TargetLocation = TargetLocation;
        Piece->StartRotation = InitialRotation;
        Piece->TargetRotation = FRotator::ZeroRotator;

        if (MoveCurveAsset)
        {
            Piece->MoveCurve = MoveCurveAsset;
        }
    }

    CurrentSpawnIndex++;
}