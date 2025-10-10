#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IRGRGhostComponent.generated.h"

struct FIRGRFrame;
struct FIRGRActorFrame;
class UIRGRClip;

UCLASS(ClassGroup=(IRGR), meta=(BlueprintSpawnableComponent))
class IRGR_API UIRGRGhostComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UIRGRGhostComponent();

    UFUNCTION(BlueprintCallable, Category="IRGR|Ghost")
    void BindClip(UIRGRClip* InClip, FName InActorTrack = "Ghost");

    UFUNCTION(BlueprintCallable, Category="IRGR|Ghost")
    void Play(float StartTime = 0.f);

    UFUNCTION(BlueprintCallable, Category="IRGR|Ghost")
    void Pause();

    UFUNCTION(BlueprintCallable, Category="IRGR|Ghost")
    void Stop();

    UFUNCTION(BlueprintCallable, Category="IRGR|Ghost")
    void SetPlaybackSpeed(float InSpeed) { PlaybackSpeed = FMath::Max(0.f, InSpeed); }

    UFUNCTION(BlueprintCallable, Category="IRGR|Ghost")
    void SetLooping(bool bInLoop) { bLoop = bInLoop; }

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
    UPROPERTY() TObjectPtr<UIRGRClip> Clip = nullptr;
    UPROPERTY(EditAnywhere, Category="IRGR|Ghost") bool bPlaying = false;
    UPROPERTY(EditAnywhere, Category="IRGR|Ghost") bool bLoop = true;
    UPROPERTY(EditAnywhere, Category="IRGR|Ghost") float PlaybackSpeed = 1.f;
    UPROPERTY(EditAnywhere, Category="IRGR|Ghost") float Playhead = 0.f;
    UPROPERTY(EditAnywhere, Category="IRGR|Ghost") FName ActorTrack = "Ghost";

    bool SampleTransformAtTime(float Time, FTransform& OutXform) const;
};
