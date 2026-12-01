#include "M50GoalTargetHandleComponent.h"
#include "M50LauncherReflection.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"
void UM50GoalTargetHandleComponent::PostEditComponentMove(bool bFinished)
{
 Super::PostEditComponentMove(bFinished);
 if(UActorComponent* Guide=SourceGuide.Get()) if(AActor* Owner=Guide->GetOwner())
  if(FStructProperty* P=CastField<FStructProperty>(M50Launcher::Property(Guide->GetClass(),TEXT("MarkerWorldOffset"))))
  {
   Guide->Modify();
   *P->ContainerPtrToValuePtr<FVector>(Guide)=GetComponentLocation()-Owner->GetActorLocation();
   Owner->MarkPackageDirty();
   if(Owner->GetWorld() && Owner->GetWorld()->WorldType==EWorldType::EditorPreview)
    if(UActorComponent* Template=Cast<UActorComponent>(Guide->GetArchetype()))
    {
     Template->Modify();
     *P->ContainerPtrToValuePtr<FVector>(Template)=GetComponentLocation()-Owner->GetActorLocation();
     Template->MarkPackageDirty();
    }
  }
}
