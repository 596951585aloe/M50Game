#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "M50RadarActor.generated.h"
class USphereComponent;
class USkeletalMeshComponent;
class UPoseableMeshComponent;
class UAnimationAsset;
class UAnimSequence;
class UAnimMontage;
class APawn;
UENUM(BlueprintType)
enum class EM50RadarState : uint8 { Hiding, Showing, NA, Gesture };
UCLASS(Blueprintable)
class M50RADARRUNTIME_API AM50RadarActor : public AActor {
 GENERATED_BODY()
public:
 AM50RadarActor();
 virtual void OnConstruction(const FTransform& Transform) override;
 virtual void BeginPlay() override;
 virtual void Tick(float DeltaSeconds) override;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Radar") TObjectPtr<USphereComponent> DetectionSphere;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Radar") TObjectPtr<USkeletalMeshComponent> AnimationSource;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Radar") TObjectPtr<UPoseableMeshComponent> RadarMesh;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Detection",meta=(ClampMin="1",Units="cm")) float DetectionRadius=300.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Animation",meta=(ClampMin="0.1",Units="s")) float IdleDuration=3.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Aim",meta=(ClampMin="0.05",Units="s")) float ReturnDuration=1.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Aim",meta=(ClampMin="0.1")) float AimSpeed=6.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Aim") FName AimBone="Radar_06";
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Aim") FVector LocalAimAxis=FVector::ForwardVector;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Aim") FVector TargetOffset=FVector(0,0,50);
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Aim") float ReturnArcDegrees=15.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Animation") TObjectPtr<UAnimSequence> HidingAnimation;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Animation") TObjectPtr<UAnimMontage> ShowMontage;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Animation") TObjectPtr<UAnimSequence> IdleAnimation;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Animation") TObjectPtr<UAnimSequence> ShakeAnimation;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Radar|Animation") TObjectPtr<UAnimSequence> NodAnimation;
 UPROPERTY(BlueprintReadOnly,Transient,Category="Radar|State") EM50RadarState State=EM50RadarState::Hiding;
 UPROPERTY(BlueprintReadOnly,Transient,Category="Radar|State") bool bHasShown=false;
 UPROPERTY(BlueprintReadOnly,Transient,Category="Radar|Aim") bool bIsAiming=false;
 UPROPERTY(BlueprintReadOnly,Transient,Category="Radar|Aim") FRotator Radar06Rotation;
 UPROPERTY(BlueprintReadOnly,Transient,Category="Radar|Aim") TObjectPtr<APawn> TargetPlayer;
 UFUNCTION(BlueprintCallable,Category="Radar|Aim") void SetRadar06Rotation(FRotator ComponentSpaceRotation);
 UFUNCTION(BlueprintPure,Category="Radar|Aim") FRotator GetRadar06Rotation() const {return Radar06Rotation;}
 UFUNCTION(BlueprintCallable,Category="Radar|Lifecycle") void ResetRadar();
 UFUNCTION(BlueprintCallable,Category="Radar|Lifecycle",meta=(WorldContext="WorldContextObject")) static void ResetAllRadars(const UObject* WorldContextObject);
 // Call on confirmed death even when the pawn is retained for a death animation.
 UFUNCTION(BlueprintCallable,Category="Radar|Lifecycle",meta=(WorldContext="WorldContextObject")) static void NotifyPlayerFullyDead(const UObject* WorldContextObject, APawn* DeadPawn);
private:
 float StateElapsed=0,ReturnElapsed=0;
 bool bReturning=false,bHadPlayer=false;
 TWeakObjectPtr<APawn> LastPlayer,SuppressedDeadPawn;
 FQuat AimDelta=FQuat::Identity,ReturnStart=FQuat::Identity;
 void Play(UAnimationAsset* Asset,bool Loop);
 void EnterIdle();
 void UpdateAim(float Dt);
};


