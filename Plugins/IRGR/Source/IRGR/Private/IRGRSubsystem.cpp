#include "IRGRSubsystem.h"
#include "IRGRClip.h"
#include "IRGRRecordingTypes.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Containers/Ticker.h"
#include "Engine/Engine.h"

// Enhanced Input
#include "EnhancedPlayerInput.h"        // for UEnhancedPlayerInput
#include "EnhancedInputSubsystems.h"


void UIRGRSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    TickerHandle = FTSTicker::GetCoreTicker().AddTicker(
        FTickerDelegate::CreateUObject(this, &UIRGRSubsystem::OnTick)
    );
}

void UIRGRSubsystem::Deinitialize()
{
    if (TickerHandle.IsValid())
    {
        FTSTicker::GetCoreTicker().RemoveTicker(TickerHandle);
        TickerHandle.Reset();
    }

    bRecording = false;
    CurrentClip = nullptr;
    TrackedActors.Reset();

    Super::Deinitialize();
}

void UIRGRSubsystem::StartRecordingWithInput(const TArray<AActor*>& ActorsToTrack,
                                             const TArray<UInputAction*>& ActionsToTrack,
                                             int32 PlayerIndex)
{
    // Reset state
    bRecording = false;
    TrackedActors.Reset();
    TrackedActions.Reset();
    TrackedPC.Reset();
    AccumulatedTime = 0.f;

    // New clip
    CurrentClip = NewObject<UIRGRClip>(this);
    if (UWorld* World = GetWorld())
    {
        CurrentClip->MapName = World->GetMapName();

        // Cache controller for the chosen player
        if (APlayerController* PC = UGameplayStatics::GetPlayerController(World, PlayerIndex))
        {
            TrackedPC = PC;
        }
    }

    // Actors
    for (AActor* A : ActorsToTrack)
    {
        if (IsValid(A)) { TrackedActors.Add(A); }
    }

    // Actions
    for (UInputAction* IA : ActionsToTrack)
    {
        if (IsValid(IA)) { TrackedActions.Add(IA); }
    }

    bRecording = true;
    UE_LOG(LogTemp, Log, TEXT("[IRGR] StartRecording: actors=%d, actions=%d, player=%d"),
           TrackedActors.Num(), TrackedActions.Num(), PlayerIndex);
}

void UIRGRSubsystem::StartRecording(const TArray<AActor*>& ActorsToTrack)
{
    StartRecordingWithInput(ActorsToTrack, /*ActionsToTrack*/{}, /*PlayerIndex*/0);
}

UObject* UIRGRSubsystem::StopRecording()
{
    bRecording = false;

    const int32 NumFrames = CurrentClip ? CurrentClip->GetNumFrames() : 0;
    const float Dur = CurrentClip ? CurrentClip->GetDurationSeconds() : 0.f;
    UE_LOG(LogTemp, Log, TEXT("[IRGR] StopRecording: Frames=%d, Duration=%.3fs"), NumFrames, Dur);

    return CurrentClip;
}

bool UIRGRSubsystem::SaveClipToFile(UObject* /*Clip*/, const FString& Path)
{
    UE_LOG(LogTemp, Log, TEXT("[IRGR] SaveClipToFile -> %s (stub)"), *Path);
    return false;
}

UObject* UIRGRSubsystem::LoadClipFromFile(const FString& Path)
{
    UE_LOG(LogTemp, Log, TEXT("[IRGR] LoadClipFromFile <- %s (stub)"), *Path);
    return nullptr;
}

AActor* UIRGRSubsystem::SpawnGhost(UObject* /*Clip*/, TSubclassOf<AActor> GhostClass)
{
    if (!GhostClass) return nullptr;
    if (UWorld* World = GetWorld())
    {
        FActorSpawnParameters Params;
        return World->SpawnActor<AActor>(GhostClass, FTransform::Identity, Params);
    }
    return nullptr;
}

// ---------- TICK ----------

bool UIRGRSubsystem::OnTick(float DeltaTime)
{
    if (!bRecording || !CurrentClip) return true;

    FIRGRFrame Frame;

    // Use world's delta if available
    if (UWorld* World = GetWorld())
    {
        Frame.DeltaTime = World->GetDeltaSeconds();
        if (Frame.DeltaTime <= 0.f) Frame.DeltaTime = DeltaTime;
    }
    else
    {
        Frame.DeltaTime = DeltaTime;
    }

    // ---- INPUTS ----
    SampleInputs(Frame);   // fills Frame.Inputs[0] if we have a player

    // ---- ACTORS ----
    for (const TWeakObjectPtr<AActor>& WeakA : TrackedActors)
    {
        if (!WeakA.IsValid()) continue;
        AActor* A = WeakA.Get();

        FIRGRActorFrame AF;
        AF.ActorPath = FName(*A->GetPathName());
        AF.Transform = A->GetActorTransform();
        Frame.Actors.Add(MoveTemp(AF));
    }

    CurrentClip->AppendFrame(Frame);
    AccumulatedTime += Frame.DeltaTime;

    return true;
}

void UIRGRSubsystem::SampleInputs(FIRGRFrame& Frame)
{
    // We’ll create one input sample per frame for the tracked player (index 0 by default).
    FIRGRInputFrame IF;
    IF.Time = AccumulatedTime; // timestamp since clip start

    // Resolve player controller and EnhancedPlayerInput
    APlayerController* PC = TrackedPC.Get();
    if (!PC)
    {
        if (UWorld* World = GetWorld())
        {
            PC = UGameplayStatics::GetPlayerController(World, 0);
            TrackedPC = PC;
        }
    }
    if (!PC || !PC->PlayerInput) { return; }

    if (UEnhancedPlayerInput* EPI = Cast<UEnhancedPlayerInput>(PC->PlayerInput))
    {
        for (const UInputAction* IA : TrackedActions)
        {
            if (!IA) continue;

            const FName AName = IA->GetFName();
            const FInputActionValue V = EPI->GetActionValue(IA);

            switch (V.GetValueType())
            {
                case EInputActionValueType::Boolean:
                {
                    if (V.Get<bool>())
                    {
                        IF.ActionsPressed.Add(AName);
                    }
                    break;
                }
                case EInputActionValueType::Axis1D:
                {
                    IF.Axes.Add(AName, V.Get<float>());
                    break;
                }
                case EInputActionValueType::Axis2D:
                {
                    const FVector2D XY = V.Get<FVector2D>();
                    IF.Axes.Add(*FString::Printf(TEXT("%s.X"), *AName.ToString()), XY.X);
                    IF.Axes.Add(*FString::Printf(TEXT("%s.Y"), *AName.ToString()), XY.Y);
                    break;
                }
                case EInputActionValueType::Axis3D:
                {
                    const FVector XYZ = V.Get<FVector>();
                    IF.Axes.Add(*FString::Printf(TEXT("%s.X"), *AName.ToString()), XYZ.X);
                    IF.Axes.Add(*FString::Printf(TEXT("%s.Y"), *AName.ToString()), XYZ.Y);
                    IF.Axes.Add(*FString::Printf(TEXT("%s.Z"), *AName.ToString()), XYZ.Z);
                    break;
                }
                default: break;
            }
        }
    }

    // Only append if we have *something*; if you prefer, always push a slot.
    if (IF.Axes.Num() > 0 || IF.ActionsPressed.Num() > 0)
    {
        Frame.Inputs.Add(MoveTemp(IF));
    }
}
