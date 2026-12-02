#include "M50GoalGuideLibrary.h"
#include "M50LauncherReflection.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"

static USceneComponent* FindGoalTarget(const AActor* Goal)
{
    if (!IsValid(Goal)) return nullptr;
    TInlineComponentArray<USceneComponent*> Components(Goal);
    for (USceneComponent* Component : Components)
        if (Component->GetFName()==TEXT("GoalMarkerUI")) return Component;
    return nullptr;
}

FVector UM50GoalGuideLibrary::GetGoalGuideTarget(const AActor* Goal)
{
    if (const USceneComponent* Target=FindGoalTarget(Goal)) return Target->GetComponentLocation();
    return IsValid(Goal) ? Goal->GetActorLocation() : FVector::ZeroVector;
}

int32 UM50GoalGuideLibrary::SynchronizeGoalGuideTargets(const UObject* Context, bool bRefreshProjection)
{
    UWorld* World=Context ? Context->GetWorld() : nullptr;
    if (!World || World->bIsTearingDown) return 0;
    int32 Count=0;
    for (TActorIterator<AActor> It(World); It; ++It)
    {
        AActor* Goal=*It;
        // Leave other guide types and actors without an authored target unchanged.
        if (!M50Launcher::ClassStarts(Goal,TEXT("BP_LevelGoal"))) continue;
        const USceneComponent* Target=FindGoalTarget(Goal);
        if (!Target) continue;
        TInlineComponentArray<UActorComponent*> Components(Goal);
        for (UActorComponent* Guide : Components)
        {
            if (!M50Launcher::ClassStarts(Guide,TEXT("BPC_GoalGuide"))) continue;
            FStructProperty* Offset=CastField<FStructProperty>(M50Launcher::Property(Guide->GetClass(),TEXT("MarkerWorldOffset")));
            if (!Offset || Offset->Struct!=TBaseStructure<FVector>::Get()) continue;
            // BPC_GoalGuide adds this world-space delta to the actor origin. Derive it
            // from the component every frame, including instance rotation/scale/attachments.
            // Old map overrides are no longer an independent source of target position.
            *Offset->ContainerPtrToValuePtr<FVector>(Guide)=Target->GetComponentLocation()-Goal->GetActorLocation();
            ++Count;
            if (bRefreshProjection && World->IsGameWorld())
            {
                UUserWidget* Widget=Cast<UUserWidget>(M50Launcher::Object(Guide,TEXT("GuideWidget")));
                if (IsValid(Widget) && Widget->IsInViewport() && Widget->IsVisible())
                {
                    if (UFunction* Update=Guide->FindFunction(TEXT("UpdateGuidePosition")))
                        if (Update->ParmsSize==0) Guide->ProcessEvent(Update,nullptr);
                    // The authored canvas is 96x96 with fixed-position images. Merely
                    // growing its viewport size leaves those images in the old corner.
                    // Scale the complete canvas around the visible target's center instead.
                    FVector2D Pivot(.5,.5);
                    for (const FName ImageName : {FName(TEXT("IMG_GoalRing")),FName(TEXT("IMG_GoalTop"))})
                    {
                        UImage* Image=Cast<UImage>(Widget->GetWidgetFromName(ImageName));
                        if (Image && Image->IsVisible())
                            if (UCanvasPanelSlot* Slot=Cast<UCanvasPanelSlot>(Image->Slot))
                            {
                                Pivot=(Slot->GetPosition()+Slot->GetSize()*.5)/96.;
                                break;
                            }
                    }
                    Widget->SetDesiredSizeInViewport(FVector2D(96,96));
                    Widget->SetAlignmentInViewport(Pivot);
                    Widget->SetRenderTransformPivot(Pivot);
                    const float Scale=FMath::Clamp(float(M50Launcher::Number(Guide,TEXT("MarkerScale"),1)),.25f,3.f);
                    Widget->SetRenderScale(FVector2D(Scale,Scale));
                }
            }
        }
    }
    return Count;
}
