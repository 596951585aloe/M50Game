#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "M50GoalTargetHandleComponent.generated.h"
UCLASS(meta=(DisplayName="Goal Target Handle (Editor Only)"))
class UM50GoalTargetHandleComponent : public USceneComponent
{
 GENERATED_BODY()
public:
 TWeakObjectPtr<UActorComponent> SourceGuide;
 virtual void PostEditComponentMove(bool bFinished) override;
};
