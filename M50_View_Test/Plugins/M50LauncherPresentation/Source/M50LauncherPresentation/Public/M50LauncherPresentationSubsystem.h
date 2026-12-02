#pragma once
#include "CoreMinimal.h"
#include "Containers/Ticker.h"
#include "Subsystems/WorldSubsystem.h"
#include "Components/Widget.h"
#include "M50LauncherPresentationSubsystem.generated.h"
class UStaticMeshComponent;
class UStaticMesh;
class UDragDropOperation;
class UMaterialParameterCollection;
USTRUCT()
struct FM50LauncherVisual
{
    GENERATED_BODY()
    TWeakObjectPtr<AActor> Source;
    TWeakObjectPtr<AActor> Display;
    TWeakObjectPtr<UStaticMeshComponent> Mesh;
    TWeakObjectPtr<UStaticMeshComponent> DisplayMesh;
    FVector Center=FVector::ZeroVector;
    FVector LastLogicalLocation=FVector::ZeroVector;
    FVector Offset=FVector::ZeroVector;
    FQuat Rotation=FQuat::Identity;
    FVector Scale=FVector::OneVector;
    double BirthTime=0;
    float FlightElapsed=0;
    bool bGhost=false;
    bool bOriginalVisible=true;
    bool bOriginalDepth=false;
    int32 OriginalStencil=0;
    bool bWasLaunched=false, bWasStopped=false, bWasBlocked=false;
};
UCLASS()
class M50LAUNCHERPRESENTATION_API UM50LauncherPresentationSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()
public:
    virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;
    UFUNCTION(BlueprintPure, Category="M50|Launcher") int32 GetPresentationCount() const { return Visuals.Num(); }
    UFUNCTION(BlueprintPure, Category="M50|Launcher") AActor* GetPresentationActor(AActor* LogicalActor) const;
    UFUNCTION(BlueprintCallable, Category="M50|Launcher|Audio") void PlayActionSound(FName Action);
    UFUNCTION(BlueprintPure, Category="M50|Launcher|Audio") int32 GetActionSoundCount(FName Action) const { return SoundEventCounts.FindRef(Action); }
private:
    void BeforeActors(UWorld* World, ELevelTick TickType, float DeltaTime);
    void AfterActors(UWorld* World, ELevelTick TickType, float DeltaTime);
    void Discover();
    void UpdateWidget(float Dt);
    void Clear();
    void UpdateRails();
    bool TickEndingReturn(float DeltaTime);
    FTSTicker::FDelegateHandle EndingTicker;
    double EndingShownAt=-1;
    bool bEndingReturnRequested=false;
    UPROPERTY(Transient) TObjectPtr<UMaterialParameterCollection> RailCollection;
    TWeakObjectPtr<UDragDropOperation> LastDragOperation;
    TMap<FName,int32> SoundEventCounts;
    UPROPERTY(Transient) TArray<FM50LauncherVisual> Visuals;
    TWeakObjectPtr<UWidget> DragWidget;
    FWidgetTransform SavedWidgetTransform;
    FVector2D MouseFollow=FVector2D::ZeroVector, LastMouse=FVector2D::ZeroVector;
    float WidgetAngle=0;
    float DiscoveryClock=0;
    double LastGhostTime=-100;
    FTransform LastGhostTransform;
    TWeakObjectPtr<UStaticMesh> LastGhostMesh;
};
