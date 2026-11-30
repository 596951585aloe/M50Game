#include "M50Debris.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "LevelSequence.h"
#include "LevelSequencePlayer.h"
#include "LevelSequenceActor.h"
UM50RandomFloatComponent::UM50RandomFloatComponent(){PrimaryComponentTick.bCanEverTick=true;PrimaryComponentTick.TickInterval=1.f/30.f;}
void UM50RandomFloatComponent::SetFloatTarget(USceneComponent* Target){TargetComponent=Target;ResetFloatOrigin();}
void UM50RandomFloatComponent::SetFloatingEnabled(bool Enabled){SetComponentTickEnabled(Enabled);}
void UM50RandomFloatComponent::ResetFloatOrigin(){
 if(!TargetComponent && GetOwner()) { if(!TargetComponentName.IsNone()){TArray<USceneComponent*> C;GetOwner()->GetComponents(C);for(auto* X:C)if(X->GetFName()==TargetComponentName){TargetComponent=X;break;}}else TargetComponent=GetOwner()->GetRootComponent(); }
 if(!TargetComponent){bReady=false;return;}
 TargetComponent->SetMobility(EComponentMobility::Movable);Origin=TargetComponent->GetRelativeTransform();
 FRandomStream R(Seed ? Seed : FMath::Rand());
 Phase=FVector(R.FRandRange(0,6.28),R.FRandRange(0,6.28),R.FRandRange(0,6.28));Frequency=FVector(R.FRandRange(.63,1.17),R.FRandRange(.71,1.31),R.FRandRange(.8,1.2));Spin=R.VRand();Time=0;bReady=true;
}
void UM50RandomFloatComponent::BeginPlay(){Super::BeginPlay();ResetFloatOrigin();}
void UM50RandomFloatComponent::TickComponent(float D,ELevelTick T,FActorComponentTickFunction* F){Super::TickComponent(D,T,F);if(!bReady||!IsValid(TargetComponent))return;Time+=D;double A=Time*Speed;
 FVector P(Sway*(FMath::Sin(A*Frequency.X+Phase.X)-FMath::Sin(Phase.X)),Sway*(FMath::Sin(A*Frequency.Y+Phase.Y)-FMath::Sin(Phase.Y)),Height*(.7*(FMath::Sin(A*Frequency.Z+Phase.Z)-FMath::Sin(Phase.Z))+.3*(FMath::Sin(A*Frequency.Z*1.414+Phase.X)-FMath::Sin(Phase.X))));
 FQuat Q(Spin,FMath::DegreesToRadians(FMath::Fmod(Time*RotationDegreesPerSecond,360.0)));TargetComponent->SetRelativeLocationAndRotation(Origin.GetLocation()+P,Origin.GetRotation()*Q);
}
AM50DebrisCluster::AM50DebrisCluster(){RootComponent=CreateDefaultSubobject<USceneComponent>(TEXT("Root"));}
void AM50DebrisCluster::OnConstruction(const FTransform& X){Super::OnConstruction(X);
 TArray<UActorComponent*> Old;GetComponents(Old);for(auto* C:Old)if(C->ComponentHasTag(TEXT("GeneratedDebris")))C->DestroyComponent();
 FRandomStream R(Seed);int I=0;for(const auto& P:Pieces){if(!P.Mesh)continue;auto* M=NewObject<UStaticMeshComponent>(this,*FString::Printf(TEXT("Debris_%d"),I));M->ComponentTags.Add(TEXT("GeneratedDebris"));M->CreationMethod=EComponentCreationMethod::UserConstructionScript;M->SetupAttachment(RootComponent);M->SetMobility(EComponentMobility::Movable);M->SetStaticMesh(P.Mesh);M->SetCollisionEnabled(ECollisionEnabled::NoCollision);M->SetRelativeTransform(P.Transform);M->RegisterComponent();
 auto* A=NewObject<UM50RandomFloatComponent>(this,*FString::Printf(TEXT("Float_%d"),I++));A->CreationMethod=EComponentCreationMethod::UserConstructionScript;A->ComponentTags.Add(TEXT("GeneratedDebris"));A->TargetComponent=M;A->Height=bLarge?R.FRandRange(2,5):R.FRandRange(10,22);A->Sway=bLarge?1:4;A->Speed=bLarge?R.FRandRange(.13,.25):R.FRandRange(.3,.7);A->RotationDegreesPerSecond=bLarge?R.FRandRange(.15,.6):R.FRandRange(1.2,6);A->Seed=0;A->RegisterComponent();}
}
AM50EndSequenceTrigger::AM50EndSequenceTrigger(){Trigger=CreateDefaultSubobject<UBoxComponent>(TEXT("ArrivalZone"));RootComponent=Trigger;Trigger->SetBoxExtent(FVector(150,150,200));Trigger->SetCollisionProfileName(TEXT("Trigger"));}
void AM50EndSequenceTrigger::BeginPlay(){Super::BeginPlay();Trigger->OnComponentBeginOverlap.AddDynamic(this,&AM50EndSequenceTrigger::Enter);}
void AM50EndSequenceTrigger::Enter(UPrimitiveComponent*,AActor* Other,UPrimitiveComponent*,int32,bool,const FHitResult&){if(auto* Pawn=Cast<APawn>(Other))if(Pawn->IsPlayerControlled())PlayEndSequence();}
bool AM50EndSequenceTrigger::PlayEndSequence(){if(bTriggerOnce&&bPlayed)return false;if(Player&&Player->IsPlaying())return false;bPlayed=true;OnReached.Broadcast();if(!Sequence)return false;ALevelSequenceActor* Actor=nullptr;Player=ULevelSequencePlayer::CreateLevelSequencePlayer(this,Sequence,FMovieSceneSequencePlaybackSettings(),Actor);if(!Player)return false;Player->OnFinished.AddDynamic(this,&AM50EndSequenceTrigger::Finished);Player->Play();return true;}
void AM50EndSequenceTrigger::ResetTrigger(){bPlayed=false;}
void AM50EndSequenceTrigger::Finished(){OnSequenceFinished.Broadcast();}
