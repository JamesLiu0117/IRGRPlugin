#pragma once
#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "IRGRSettings.generated.h"

UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="IRGR"))
class IRGR_API UIRGRSettings : public UDeveloperSettings
{
    GENERATED_BODY()
public:
#if WITH_EDITOR
    // Put this page under Project Settings → Plugins
    virtual FName GetCategoryName() const override { return TEXT("Plugins"); }
    // The visible section name (“IRGR”) in the sidebar
    virtual FText GetSectionText() const override { return NSLOCTEXT("IRGR", "IRGRSettingsSection", "IRGR"); }
#endif

    /** Character class used for the “player” ghost (should have SkeletalMesh + AnimBP). */
    UPROPERTY(EditAnywhere, Config, Category="Ghost")
    TSubclassOf<class ACharacter> GhostCharacterClass;

    /** Map: Input Action Name -> Montage to play when that action becomes pressed during playback. */
    UPROPERTY(EditAnywhere, Config, Category="Gestures")
    TMap<FName, TSoftObjectPtr<class UAnimMontage>> ActionToMontage;
};
