#include "M50RadarActor.h"
#include "Components/SphereComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"
AM50RadarActor::AM50RadarActor() {
 PrimaryActorTick.bCanEverTick=true;
 PrimaryActorTick.TickGroup=TG_PostPhysics;
 auto* Root=CreateDefaultSubobject<USceneComponent>(TEXT("Root")); SetRootComponent(Root);
 DetectionSphere=CreateDefaultSubobject<USphereComponent>(TEXT("DetectionSphere"));
 DetectionSphere->SetupAttachment(Root); DetectionSphere->InitSphereRadius(300);
 DetectionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
 DetectionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
 DetectionSphere->SetCollisionResponseToChannel(ECC_Pawn,ECR_Overlap);
 DetectionSphere->SetGenerateOverlapEvents(true); DetectionSphere->SetHiddenInGame(true);
 DetectionSphere->ShapeColor=FColor::Cyan;
 AnimationSource=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("AnimationSource"));
 AnimationSource->SetupAttachment(Root); AnimationSource->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 AnimationSource->SetVisibility(false); AnimationSource->SetHiddenInGame(true);
 AnimationSource->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
 AnimationSource->bEnableUpdateRateOptimizations=false;
 RadarMesh=CreateDefaultSubobject<UPoseableMeshComponent>(TEXT("RadarMesh"));
 RadarMesh->SetupAttachment(Root); RadarMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 static ConstructorHelpers::FObjectFinder<USkeletalMesh> Mesh(TEXT("/Game/Art/Character/Mesh/M50_Radar/M50Radar_Set_TS.M50Radar_Set_TS"));
 if(Mesh.Succeeded()) {AnimationSource->SetSkeletalMeshAsset(Mesh.Object); RadarMesh->SetSkinnedAssetAndUpdate(Mesh.Object);}
 static ConstructorHelpers::FObjectFinder<UAnimSequence> H(TEXT("/Game/Art/Character/Mesh/M50_Radar/M50Radar_Set_TSM50_Radar_Set_Radar_Hiding"));
 static ConstructorHelpers::FObjectFinder<UAnimSequence> I(TEXT("/Game/Art/Character/Mesh/M50_Radar/M50Radar_Set_TSM50_Radar_Set_Radar_NA"));
 static ConstructorHelpers::FObjectFinder<UAnimSequence> S(TEXT("/Game/Art/Character/Mesh/M50_Radar/M50Radar_Set_TSM50_Radar_Set_Radar_ShakeHead"));
 static ConstructorHelpers::FObjectFinder<UAnimSequence> N(TEXT("/Game/Art/Character/Mesh/M50_Radar/M50Radar_Set_TSM50_Radar_Set_Radar_Nod"));
 HidingAnimation=H.Object;IdleAnimation=I.Object;ShakeAnimation=S.Object;NodAnimation=N.Object;
}
void AM50RadarActor::OnConstruction(const FTransform& T) {
 Super::OnConstruction(T); DetectionSphere->SetSphereRadius(FMath::Max(1.f,DetectionRadius));
 DetectionSphere->SetHiddenInGame(true);
 if(!GetWorld()->IsGameWorld() && HidingAnimation) {
  AnimationSource->PlayAnimation(HidingAnimation,true);
  AnimationSource->TickAnimation(0,false); AnimationSource->RefreshBoneTransforms();
  RadarMesh->CopyPoseFromSkeletalComponent(AnimationSource);
 }
}
void AM50RadarActor::BeginPlay() {
 Super::BeginPlay(); AddTickPrerequisiteComponent(AnimationSource);
 DetectionSphere->SetSphereRadius(FMath::Max(1.f,DetectionRadius)); ResetRadar();
}
void AM50RadarActor::Play(UAnimationAsset* Asset,bool Loop) {
 if(Asset) AnimationSource->PlayAnimation(Asset,Loop);
}
void AM50RadarActor::EnterIdle() {State=EM50RadarState::NA;StateElapsed=0;Play(IdleAnimation,true);}
void AM50RadarActor::ResetRadar() {
 bHasShown=false;bIsAiming=false;bReturning=false;StateElapsed=0;ReturnElapsed=0;
 AimDelta=FQuat::Identity;TargetPlayer=nullptr;SuppressedDeadPawn.Reset();State=EM50RadarState::Hiding;
 Play(HidingAnimation,true);
}
void AM50RadarActor::ResetAllRadars(const UObject* Context) {
 UWorld* W=GEngine->GetWorldFromContextObject(Context,EGetWorldErrorMode::ReturnNull);
 if(W) for(TActorIterator<AM50RadarActor> It(W);It;++It) It->ResetRadar();
}
void AM50RadarActor::NotifyPlayerFullyDead(const UObject* Context,APawn* DeadPawn) {
 UWorld* W=GEngine->GetWorldFromContextObject(Context,EGetWorldErrorMode::ReturnNull);
 if(W) for(TActorIterator<AM50RadarActor> It(W);It;++It) {It->ResetRadar(); It->SuppressedDeadPawn=DeadPawn;}
}
void AM50RadarActor::SetRadar06Rotation(FRotator R) {
 const FQuat Base=AnimationSource->GetSocketTransform(AimBone,RTS_Component).GetRotation();
 AimDelta=FQuat(FVector::UpVector,FMath::DegreesToRadians(FMath::FindDeltaAngleDegrees(Base.Rotator().Yaw,R.Yaw)));
 Radar06Rotation=(AimDelta*Base).Rotator();
 RadarMesh->SetBoneRotationByName(AimBone,Radar06Rotation,EBoneSpaces::ComponentSpace);
}
void AM50RadarActor::Tick(float Dt) {
 Super::Tick(Dt);
 // All lifecycle flags live on this actor, never in SaveGame or GameInstance.
 APawn* LocalPlayer=nullptr;
 for(FConstPlayerControllerIterator It=GetWorld()->GetPlayerControllerIterator();It;++It) {
  if(It->IsValid() && It->Get()->GetPawn()) {LocalPlayer=It->Get()->GetPawn();break;}
 }
 if(bHadPlayer && !LocalPlayer) ResetRadar();
 if(LocalPlayer && LastPlayer.Get()!=LocalPlayer) {ResetRadar();SuppressedDeadPawn.Reset();}
 LastPlayer=LocalPlayer;bHadPlayer=(LocalPlayer!=nullptr);
 TargetPlayer=nullptr;
 float Best=MAX_flt;
 TArray<AActor*> Candidates; DetectionSphere->GetOverlappingActors(Candidates,APawn::StaticClass());
 for(AActor* A:Candidates) {
  APawn* P=Cast<APawn>(A);
  if(P && P->IsPlayerControlled() && P!=SuppressedDeadPawn.Get()) {
   const float D=FVector::DistSquared(P->GetActorLocation(),GetActorLocation());
   if(D<Best) {Best=D;TargetPlayer=P;}
  }
 }
 StateElapsed+=Dt;
 if(State==EM50RadarState::Hiding && TargetPlayer && !bHasShown) {
  bHasShown=true;State=EM50RadarState::Showing;StateElapsed=0;Play(ShowMontage,false);
 }
 else if(State==EM50RadarState::Showing && ShowMontage && StateElapsed>=ShowMontage->GetPlayLength()) EnterIdle();
 else if(State==EM50RadarState::NA && StateElapsed>FMath::Max(.1f,IdleDuration)) {
  UAnimSequence* Gesture=FMath::RandBool()?ShakeAnimation.Get():NodAnimation.Get();
  if(Gesture) {State=EM50RadarState::Gesture;StateElapsed=0;Play(Gesture,false);}
 }
 else if(State==EM50RadarState::Gesture) {
  auto* Inst=AnimationSource->GetSingleNodeInstance();
  if(Inst && StateElapsed>=Inst->GetLength()) EnterIdle();
 }
 RadarMesh->CopyPoseFromSkeletalComponent(AnimationSource);
 UpdateAim(Dt);
}
void AM50RadarActor::UpdateAim(float Dt) {
 const bool Aim=TargetPlayer && (State==EM50RadarState::NA || State==EM50RadarState::Gesture);
 const FTransform BoneCS=AnimationSource->GetSocketTransform(AimBone,RTS_Component);
 if(Aim) {
  const FVector TargetCS=RadarMesh->GetComponentTransform().InverseTransformPosition(TargetPlayer->GetActorLocation()+TargetOffset);
  FVector Direction=TargetCS-BoneCS.GetLocation(); Direction.Z=0.f; Direction.Normalize();
  FVector Axis=BoneCS.GetRotation().RotateVector(LocalAimAxis.GetSafeNormal()); Axis.Z=0.f; Axis.Normalize();
  // Only yaw about the radar component's vertical Z axis. Target height cannot tilt the radar.
  const float Angle=FMath::Atan2(FVector::CrossProduct(Axis,Direction).Z,FVector::DotProduct(Axis,Direction));
  const FQuat Desired(FVector::UpVector,Angle);
  AimDelta=FQuat::Slerp(AimDelta,Desired,1.f-FMath::Exp(-FMath::Max(.1f,AimSpeed)*Dt)).GetNormalized();
  bReturning=false;
 } else {
  if(bIsAiming) {bReturning=true;ReturnStart=AimDelta;ReturnElapsed=0;}
  if(bReturning) {
   ReturnElapsed+=Dt;
   const float T=FMath::Clamp(ReturnElapsed/FMath::Max(.05f,ReturnDuration),0.f,1.f);
   const float U=T*T*(3.f-2.f*T);
   // Spherical cubic Bezier, evaluated by de Casteljau; eased parameter gives zero endpoint velocity.
   const FQuat P1=(FQuat(FVector::UpVector,FMath::DegreesToRadians(ReturnArcDegrees))*FQuat::Slerp(ReturnStart,FQuat::Identity,.25f)).GetNormalized();
   const FQuat P2=(FQuat(FVector::UpVector,FMath::DegreesToRadians(-ReturnArcDegrees*.35f))*FQuat::Slerp(ReturnStart,FQuat::Identity,.75f)).GetNormalized();
   const FQuat A=FQuat::Slerp(ReturnStart,P1,U),B=FQuat::Slerp(P1,P2,U),C=FQuat::Slerp(P2,FQuat::Identity,U);
   AimDelta=FQuat::Slerp(FQuat::Slerp(A,B,U),FQuat::Slerp(B,C,U),U).GetNormalized();
   if(T>=1.f) {bReturning=false;AimDelta=FQuat::Identity;}
  }
 }
 bIsAiming=Aim;
 Radar06Rotation=(AimDelta*BoneCS.GetRotation()).Rotator();
 RadarMesh->SetBoneRotationByName(AimBone,Radar06Rotation,EBoneSpaces::ComponentSpace);
}



