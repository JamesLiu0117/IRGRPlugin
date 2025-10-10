#pragma once
#include "Kismet/BlueprintFunctionLibrary.h"
#include "IRGRBlueprintLibrary.generated.h"

class UIRGRClip;

UCLASS()
class IRGR_API UIRGRBlueprintLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="IRGR", meta=(WorldContext="WorldContextObject"))
    static void IRGR_StartRecording(UObject* WorldContextObject, const TArray<AActor*>& ActorsToTrack);

    UFUNCTION(BlueprintCallable, Category="IRGR", meta=(WorldContext="WorldContextObject"))
    static UObject* IRGR_StopRecording(UObject* WorldContextObject);

    // --- Test helpers ---
    UFUNCTION(BlueprintCallable, Category="IRGR|Test", meta=(WorldContext="WorldContextObject"))
    static UIRGRClip* IRGR_MakeTestClip_Circle(UObject* WorldContextObject,
                                               float DurationSeconds = 5.f,
                                               float Radius = 300.f,
                                               float Height = 100.f,
                                               float FPS = 60.f);

    // (optional, handy for real recordings)
    UFUNCTION(BlueprintPure, Category="IRGR|Clip")
    static void IRGR_ListActorTracks(const UIRGRClip* Clip, TArray<FName>& OutTracks);
    
};
