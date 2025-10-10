#pragma once
#include "CoreMinimal.h"
#include "IRGRRecordingTypes.h"
#include "IRGRClip.generated.h"

UCLASS(BlueprintType)
class IRGR_API UIRGRClip : public UObject
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FString MapName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FIRGRFrame> Frames;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TMap<FName, FString> Tags;  // e.g., "Death" -> "00:12.4"

    UFUNCTION(BlueprintCallable, Category="IRGR|Clip")
    int32 GetNumFrames() const { return Frames.Num(); }

    UFUNCTION(BlueprintCallable, Category="IRGR|Clip")
    float GetDurationSeconds() const;

    UFUNCTION(BlueprintCallable, Category="IRGR|Clip")
    void Reset();

    UFUNCTION(BlueprintCallable, Category="IRGR|Clip")
    void AppendFrame(const FIRGRFrame& Frame);
};
