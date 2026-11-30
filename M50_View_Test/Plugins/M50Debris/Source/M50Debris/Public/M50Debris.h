#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "M50Debris.generated.h"
class ULevelSequence; class ULevelSequencePlayer;
UCLASS(ClassGroup=(M50),meta=(BlueprintSpawnableComponent),BlueprintType)
class M50DEBRIS_API UM50RandomFloatComponent : public UActorComponent {
 GENERATED_BODY()
public:
 UM50RandomFloatComponent();
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Float") TObjectPtr<USceneComponent> TargetComponent;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Float") FName TargetComponentName;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Float",meta=(ClampMin="0")) float Height=18;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Float",meta=(ClampMin="0")) float Sway=5;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Float",meta=(ClampMin="0")) float Speed=0.5;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Float") float RotationDegreesPerSecond=4;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Float") int32 Seed=0;
 UFUNCTION(BlueprintCallable,Category="Float") void SetFloatTarget(USceneComponent* Target);
 UFUNCTION(BlueprintCallable,Category="Float") void SetFloatingEnabled(bool Enabled);
 UFUNCTION(BlueprintCallable,Category="Float") void ResetFloatOrigin();
 virtual void BeginPlay() override;
 virtual void TickComponent(float Delta,ELevelTick Tick,FActorComponentTickFunction* Fn) override;
private:
 FTransform Origin; double Time=0; FVector Phase,Frequency,Spin; bool bReady=false;
};
USTRUCT(BlueprintType)
struct FM50DebrisPiece { GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Debris") TObjectPtr<UStaticMesh> Mesh;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Debris") FTransform Transform;
};
UCLASS(Blueprintable)
class M50DEBRIS_API AM50DebrisCluster : public AActor {
 GENERATED_BODY()
public:
 AM50DebrisCluster();
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Debris") TArray<FM50DebrisPiece> Pieces;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Debris") bool bLarge=false;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Debris") int32 Seed=147;
 virtual void OnConstruction(const FTransform& Transform) override;
};
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FM50SequenceEvent);
UCLASS(Blueprintable)
class M50DEBRIS_API AM50EndSequenceTrigger : public AActor {
 GENERATED_BODY()
public:
 AM50EndSequenceTrigger();
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Sequence") TObjectPtr<UBoxComponent> Trigger;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Sequence") TObjectPtr<ULevelSequence> Sequence;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Sequence") bool bTriggerOnce=true;
 UPROPERTY(BlueprintAssignable,Category="Sequence") FM50SequenceEvent OnReached;
 UPROPERTY(BlueprintAssignable,Category="Sequence") FM50SequenceEvent OnSequenceFinished;
 UFUNCTION(BlueprintCallable,Category="Sequence") bool PlayEndSequence();
 UFUNCTION(BlueprintCallable,Category="Sequence") void ResetTrigger();
protected: virtual void BeginPlay() override;
private:
 bool bPlayed=false;
 UPROPERTY() TObjectPtr<ULevelSequencePlayer> Player;
 UFUNCTION() void Enter(UPrimitiveComponent* Overlapped,AActor* Other,UPrimitiveComponent* OtherComp,int32 Index,bool Sweep,const FHitResult& Hit);
 UFUNCTION() void Finished();
};

