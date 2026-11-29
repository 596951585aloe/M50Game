#pragma once
#include "CoreMinimal.h"
#include "EditorSubsystem.h"
#include "TickableEditorObject.h"
#include "M50LauncherGuideSubsystem.generated.h"
class UStaticMeshComponent;
class UTextRenderComponent;
class UMaterialInstanceDynamic;
class UCanvas;
USTRUCT()
struct FM50RailEditorGuide
{
    GENERATED_BODY()
    TWeakObjectPtr<AActor> Host;
    bool bX=false;
    TWeakObjectPtr<UStaticMeshComponent> Surface;
    TArray<TWeakObjectPtr<UTextRenderComponent>> Labels;
};
UCLASS()
class UM50LauncherGuideSubsystem : public UEditorSubsystem, public FTickableEditorObject
{
    GENERATED_BODY()
public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;
    virtual void Tick(float DeltaTime) override;
    virtual bool IsTickable() const override;
    virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(UM50LauncherGuideSubsystem,STATGROUP_Tickables); }
    UFUNCTION(BlueprintCallable, Category="M50|Launcher") void RefreshGuides();
private:
    void DrawLabels(UCanvas* Canvas, APlayerController* Player);
    void RemoveGuides();
    FDelegateHandle DrawHandle;
    UPROPERTY(Transient) TArray<FM50RailEditorGuide> Guides;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> SurfaceMaterial;
    TWeakObjectPtr<UWorld> LastWorld;
};
