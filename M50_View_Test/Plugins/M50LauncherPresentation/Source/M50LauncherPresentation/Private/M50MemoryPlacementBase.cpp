#include "M50MemoryPlacementBase.h"
#include "M50LauncherReflection.h"
#include "Sound/SoundBase.h"
AM50MemoryPlacementBase::AM50MemoryPlacementBase()
{ PrimaryActorTick.bCanEverTick=true; PrimaryActorTick.TickGroup=TG_PostUpdateWork; }
USoundBase* AM50MemoryPlacementBase::ChooseNextPlaceSound()
{
 if(!bCapturedOriginalSound)
 { OriginalPlaceSound=Cast<USoundBase>(M50Launcher::Object(this,TEXT("PlaceSound"))); bCapturedOriginalSound=true; }
 TArray<USoundBase*> Valid;
 for(USoundBase* Sound:PlaceSounds) if(IsValid(Sound)) Valid.Add(Sound);
 USoundBase* Selected=Valid.Num()>0 ? Valid[FMath::RandRange(0,Valid.Num()-1)] : OriginalPlaceSound.Get();
 if(FObjectPropertyBase* P=CastField<FObjectPropertyBase>(M50Launcher::Property(GetClass(),TEXT("PlaceSound"))))
  P->SetObjectPropertyValue_InContainer(this,Selected);
 return Selected;
}
void AM50MemoryPlacementBase::BeginPlay()
{
 OriginalPlaceSound=Cast<USoundBase>(M50Launcher::Object(this,TEXT("PlaceSound")));
 bCapturedOriginalSound=true; ChooseNextPlaceSound(); LastPlacedCount=int32(M50Launcher::Number(this,TEXT("PlacedCount")));
 Super::BeginPlay();
}
void AM50MemoryPlacementBase::Tick(float Dt)
{
 Super::Tick(Dt);
 const int32 Count=int32(M50Launcher::Number(this,TEXT("PlacedCount")));
 if(Count!=LastPlacedCount) { LastPlacedCount=Count; ChooseNextPlaceSound(); }
}
