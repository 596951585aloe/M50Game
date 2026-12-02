#pragma once
#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "M50GoalGuideLibrary.generated.h"

/** GoalMarkerUI is the authored target; screen guidance must use that same world point. */
UCLASS()
class M50LAUNCHERPRESENTATION_API UM50GoalGuideLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintPure, Category="M50|Goal Guide")
    static FVector GetGoalGuideTarget(const AActor* Goal);

    UFUNCTION(BlueprintCallable, Category="M50|Goal Guide", meta=(WorldContext="WorldContextObject"))
    static int32 SynchronizeGoalGuideTargets(const UObject* WorldContextObject, bool bRefreshProjection=false);
};
