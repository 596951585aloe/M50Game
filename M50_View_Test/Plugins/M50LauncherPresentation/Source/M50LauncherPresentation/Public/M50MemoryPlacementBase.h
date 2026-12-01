#pragma once
#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "M50MemoryPlacementBase.generated.h"
class USoundBase;
/** Optional random placement sounds for the existing T08 placement Blueprint. */
UCLASS()
class M50LAUNCHERPRESENTATION_API AM50MemoryPlacementBase : public ATriggerBox
{
 GENERATED_BODY()
public:
 AM50MemoryPlacementBase();
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Audio|Interaction", meta=(DisplayName="Place Sound List", ToolTip="One or more sounds, chosen randomly for each successful placement. Empty entries are ignored. An empty list uses the original Place Sound."))
 TArray<TObjectPtr<USoundBase>> PlaceSounds;
 UFUNCTION(BlueprintCallable, Category="Audio|Interaction") USoundBase* ChooseNextPlaceSound();
 virtual void BeginPlay() override;
 virtual void Tick(float DeltaSeconds) override;
private:
 UPROPERTY(Transient) TObjectPtr<USoundBase> OriginalPlaceSound;
 int32 LastPlacedCount=0;
 bool bCapturedOriginalSound=false;
};
