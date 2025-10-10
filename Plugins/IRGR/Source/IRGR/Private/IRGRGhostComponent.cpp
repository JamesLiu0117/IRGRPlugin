#include "IRGRGhostComponent.h"
#include "IRGRClip.h"
#include "IRGRRecordingTypes.h"
#include "GameFramework/Actor.h"

UIRGRGhostComponent::UIRGRGhostComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UIRGRGhostComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UIRGRGhostComponent::BindClip(UIRGRClip* InClip, FName InActorTrack)
{
    Clip = InClip;
    ActorTrack = InActorTrack;
}

void UIRGRGhostComponent::Play(float StartTime)
{
    Playhead = FMath::Max(0.f, StartTime);
    bPlaying = true;
}

void UIRGRGhostComponent::Pause()
{
    bPlaying = false;
}

void UIRGRGhostComponent::Stop()
{
    bPlaying = false;
    Playhead = 0.f;
}

void UIRGRGhostComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    if (!bPlaying || !Clip) return;

    Playhead += DeltaTime * PlaybackSpeed;

    const float Duration = Clip->GetDurationSeconds();
    if (Duration <= KINDA_SMALL_NUMBER) return;

    if (Playhead > Duration)
    {
        if (bLoop) { Playhead = FMath::Fmod(Playhead, Duration); }
        else       { Playhead = Duration; bPlaying = false; }
    }

    FTransform T;
    if (SampleTransformAtTime(Playhead, T))
    {
        if (AActor* Owner = GetOwner())
        {
            Owner->SetActorTransform(T);
        }
    }
}

bool UIRGRGhostComponent::SampleTransformAtTime(float Time, FTransform& OutXform) const
{
    if (!Clip || Clip->Frames.Num() == 0) return false;

    float Acc = 0.f;
    int32 PrevIndex = -1;

    for (int32 i = 0; i < Clip->Frames.Num(); ++i)
    {
        const float NextAcc = Acc + Clip->Frames[i].DeltaTime;
        if (Time <= NextAcc)
        {
            // Find current frame sample
            const TArray<FIRGRActorFrame>& CurActors = Clip->Frames[i].Actors;
            const FIRGRActorFrame* Cur = CurActors.FindByPredicate([this](const FIRGRActorFrame& AF){ return AF.ActorPath == ActorTrack; });
            if (!Cur) return false;

            OutXform = Cur->Transform;

            // Interpolate from previous frame if available
            if (PrevIndex >= 0 && Clip->Frames[PrevIndex].DeltaTime > 0.f)
            {
                const TArray<FIRGRActorFrame>& PrevActors = Clip->Frames[PrevIndex].Actors;
                const FIRGRActorFrame* Prev = PrevActors.FindByPredicate([this](const FIRGRActorFrame& AF){ return AF.ActorPath == ActorTrack; });
                if (Prev)
                {
                    const float Alpha = (Time - Acc) / Clip->Frames[i].DeltaTime;
                    FTransform Blended;
                    Blended.Blend(Prev->Transform, Cur->Transform, FMath::Clamp(Alpha, 0.f, 1.f));
                    OutXform = Blended;
                }
            }
            return true;
        }
        PrevIndex = i;
        Acc = NextAcc;
    }
    return false;
}
