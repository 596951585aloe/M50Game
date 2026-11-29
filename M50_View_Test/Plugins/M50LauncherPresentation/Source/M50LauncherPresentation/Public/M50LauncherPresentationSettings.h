#pragma once
#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "M50LauncherPresentationSettings.generated.h"
class USoundBase;

USTRUCT(BlueprintType)
struct FM50LauncherActionSound
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, Category="Sound") TSoftObjectPtr<USoundBase> Sound;
    UPROPERTY(EditAnywhere, Category="Sound", meta=(ClampMin="0",ClampMax="2")) float Volume=1.f;
    UPROPERTY(EditAnywhere, Category="Sound", meta=(ClampMin="0.5",ClampMax="2")) float Pitch=1.f;
};

UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="M50 Launcher Presentation"))
class M50LAUNCHERPRESENTATION_API UM50LauncherPresentationSettings : public UDeveloperSettings
{
    GENERATED_BODY()
public:
    virtual FName GetCategoryName() const override { return TEXT("Plugins"); }
    UPROPERTY(Config, EditAnywhere, Category="General") bool bEnablePresentation = true;
    UPROPERTY(Config, EditAnywhere, Category="Audio") bool bEnableActionSounds = true;
    UPROPERTY(Config, EditAnywhere, Category="Audio", meta=(ClampMin="0",ClampMax="2")) float ActionSoundVolume=.7f;
    UPROPERTY(Config, EditAnywhere, Category="Audio", meta=(DisplayName="Drag Start (once)")) FM50LauncherActionSound DragStartSound;
    UPROPERTY(Config, EditAnywhere, Category="Audio", meta=(DisplayName="Launch Click")) FM50LauncherActionSound LaunchSound;
    UPROPERTY(Config, EditAnywhere, Category="Audio", meta=(DisplayName="Stop In Air Click")) FM50LauncherActionSound StopSound;
    UPROPERTY(Config, EditAnywhere, Category="Audio", meta=(DisplayName="Wall Collision")) FM50LauncherActionSound WallSound;
    UPROPERTY(Config, EditAnywhere, Category="Drag", meta=(ClampMin="0",ClampMax="20",Units="cm")) float PreviewSurfaceClearance=2.f;
    UPROPERTY(Config, EditAnywhere, Category="Drag", meta=(ClampMin="0.02", ClampMax="0.4", Units="s")) float DragFollowTime = .15f;
    UPROPERTY(Config, EditAnywhere, Category="Drag", meta=(ClampMin="0", ClampMax="12", Units="deg")) float DragMaxTilt = 4.f;
    UPROPERTY(Config, EditAnywhere, Category="Pending", meta=(ClampMin="0", ClampMax="20", Units="cm")) float PendingLift = 6.f;
    UPROPERTY(Config, EditAnywhere, Category="Pending", meta=(ClampMin="0", ClampMax="10", Units="cm")) float BobAmplitude = 2.f;
    UPROPERTY(Config, EditAnywhere, Category="Pending", meta=(ClampMin="0", ClampMax="5")) float BobFrequency = 1.5f;
    UPROPERTY(Config, EditAnywhere, Category="Pending", meta=(ClampMin="0", ClampMax="5", Units="deg")) float PendingTilt = 1.2f;
    UPROPERTY(Config, EditAnywhere, Category="Launch", meta=(ClampMin="0.15", ClampMax="2", Units="s")) float LaunchEaseDuration = .65f;
    UPROPERTY(Config, EditAnywhere, Category="Launch", meta=(ClampMin="0", ClampMax="0.6")) float LaunchEaseStrength = .3f;
    UPROPERTY(Config, EditAnywhere, Category="Launch", meta=(ClampMin="0", ClampMax="30", Units="cm")) float MaxVisualLead = 15.f;
    UPROPERTY(Config, EditAnywhere, Category="Launch", meta=(ClampMin="0.02", ClampMax="0.3", Units="s")) float SettleTime = .12f;
    UPROPERTY(Config, EditAnywhere, Category="Editor Guides") bool bShowEditorGuides = true;
    UPROPERTY(Config, EditAnywhere, Category="Editor Guides", meta=(ClampMin="0.5", ClampMax="6")) float GuideLineThickness = 1.6f;
    UPROPERTY(Config, EditAnywhere, Category="Editor Guides", meta=(ClampMin="10", ClampMax="80", DisplayName="Guide Text Size (pixels)")) float GuideTextSize = 22.f;
};
