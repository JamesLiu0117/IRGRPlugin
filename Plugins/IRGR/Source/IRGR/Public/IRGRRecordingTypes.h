#pragma once
#include "CoreMinimal.h"
#include "IRGRRecordingTypes.generated.h"

USTRUCT(BlueprintType)
struct IRGR_API FIRGRInputFrame
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) float Time = 0.f; 
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TMap<FName, float> Axes;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TSet<FName> ActionsPressed;
};

USTRUCT(BlueprintType)
struct IRGR_API FIRGRActorFrame
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName ActorPath; 
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FTransform Transform;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector LinearVel = FVector::ZeroVector;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector AngularVel = FVector::ZeroVector;
};

USTRUCT(BlueprintType)
struct IRGR_API FIRGRFrame
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) float DeltaTime = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FIRGRInputFrame> Inputs;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FIRGRActorFrame> Actors;
};