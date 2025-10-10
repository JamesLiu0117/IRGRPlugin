#include "IRGRBlueprintLibrary.h"
#include "IRGRSubsystem.h"
#include "IRGRClip.h"
#include "IRGRRecordingTypes.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/GameInstance.h"

static UIRGRSubsystem* GetIRGR(UObject* WorldContextObject)
{
    if (!WorldContextObject) return nullptr;
    if (UWorld* World = WorldContextObject->GetWorld())
    {
        if (UGameInstance* GI = World->GetGameInstance())
        {
            return GI->GetSubsystem<UIRGRSubsystem>();
        }
    }
    return nullptr;
}

void UIRGRBlueprintLibrary::IRGR_StartRecording(UObject* WorldContextObject, const TArray<AActor*>& ActorsToTrack)
{
    if (auto* Sys = GetIRGR(WorldContextObject))
    {
        Sys->StartRecording(ActorsToTrack);
    }
}

UObject* UIRGRBlueprintLibrary::IRGR_StopRecording(UObject* WorldContextObject)
{
    if (auto* Sys = GetIRGR(WorldContextObject))
    {
        return Sys->StopRecording();
    }
    return nullptr;
}

UIRGRClip* UIRGRBlueprintLibrary::IRGR_MakeTestClip_Circle(UObject* WorldContextObject,
                                                           float DurationSeconds, float Radius, float Height, float FPS)
{
    UWorld* World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
    UIRGRClip* Clip = NewObject<UIRGRClip>(World);
    Clip->MapName = World ? World->GetMapName() : FString("Unknown");

    const float UsedFPS = FMath::Max(1.f, FPS);
    const int32 FrameCount = FMath::Max(1, FMath::RoundToInt(DurationSeconds * UsedFPS));
    const float Dt = 1.f / UsedFPS;

    float t = 0.f;
    for (int32 i = 0; i < FrameCount; ++i)
    {
        const float Theta = (t / DurationSeconds) * 2.f * UE_PI;
        const FVector Pos(Radius * FMath::Cos(Theta) + 1000, Radius * FMath::Sin(Theta) + 1000, Height);
        const FRotator Rot(0.f, FMath::RadiansToDegrees(Theta) + 90.f, 0.f);

        FIRGRActorFrame AF;
        AF.ActorPath = FName("Ghost"); 
        AF.Transform = FTransform(Rot, Pos, FVector(1.f));

        FIRGRFrame Frame;
        Frame.DeltaTime = Dt;
        Frame.Actors.Add(AF);
        Clip->Frames.Add(Frame);

        t += Dt;
    }
    return Clip;
}

void UIRGRBlueprintLibrary::IRGR_ListActorTracks(const UIRGRClip* Clip, TArray<FName>& OutTracks)
{
    OutTracks.Reset();
    if (!Clip) return;

    // Scan a few frames to find distinct tracks
    const int32 ScanCount = FMath::Min(Clip->Frames.Num(), 60); // cheap
    TSet<FName> Unique;
    for (int32 i = 0; i < ScanCount; ++i)
    {
        for (const FIRGRActorFrame& AF : Clip->Frames[i].Actors)
        {
            Unique.Add(AF.ActorPath);
        }
    }

    // Copy set elements to the output array
    OutTracks.Reserve(Unique.Num());
    for (const FName& Name : Unique)
    {
        OutTracks.Add(Name);
    }
}

