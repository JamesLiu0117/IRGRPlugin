#pragma once
#include "Subsystems/GameInstanceSubsystem.h"
#include "CoreMinimal.h"
#include "InputAction.h"
#include "IRGRSubsystem.generated.h"

class UIRGRClip;
class AActor;

UCLASS()
class IRGR_API UIRGRSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    // Subsystem life-cycle
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintCallable, Category="IRGR")
    void StartRecording(const TArray<AActor*>& ActorsToTrack);

    UFUNCTION(BlueprintCallable, Category="IRGR")
    void StartRecordingWithInput(const TArray<AActor*>& ActorsToTrack,
                                 const TArray<UInputAction*>& ActionsToTrack,
                                 int32 PlayerIndex = 0);

    UFUNCTION(BlueprintCallable, Category="IRGR")
    UObject* StopRecording(); // returns UIRGRClip* as UObject* for now

    UFUNCTION(BlueprintCallable, Category="IRGR")
    bool SaveClipToFile(UObject* Clip, const FString& Path);

    UFUNCTION(BlueprintCallable, Category="IRGR")
    UObject* LoadClipFromFile(const FString& Path);

    UFUNCTION(BlueprintCallable, Category="IRGR|Playback")
    AActor* SpawnGhost(UObject* Clip, TSubclassOf<AActor> GhostClass);

private:
    bool OnTick(float DeltaTime);
    FTSTicker::FDelegateHandle TickerHandle;

    // Recording state
    UPROPERTY() TObjectPtr<UIRGRClip> CurrentClip = nullptr;
    bool bRecording = false;

    float AccumulatedTime = 0.f;
    
    // Actors we’re sampling each frame
    TArray<TWeakObjectPtr<AActor>> TrackedActors;

    TWeakObjectPtr<APlayerController> TrackedPC;
    TArray<TObjectPtr<const UInputAction>> TrackedActions;

    void SampleInputs(struct FIRGRFrame& Frame); // defined in .cpp
};
