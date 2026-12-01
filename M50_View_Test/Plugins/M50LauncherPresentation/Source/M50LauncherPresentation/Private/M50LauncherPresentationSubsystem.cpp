#include "M50LauncherPresentationSubsystem.h"
#include "M50LauncherPresentationSettings.h"
#include "M50LauncherReflection.h"
#include "M50GoalGuideLibrary.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/DragDropOperation.h"
#include "Framework/Application/SlateApplication.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Materials/MaterialParameterCollection.h"
#include "Materials/MaterialParameterCollectionInstance.h"


#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"
#include "UObject/UObjectIterator.h"
static void TranslateLauncherTutorial(UWorld* World)
{
    static const TMap<FString,FString> Translations = {
        {TEXT("1/6  拖拽构件"), TEXT("1/6  Drag a piece")},
        {TEXT("按住左键，将左侧构件拖入场景"), TEXT("Hold LMB and drag a piece into the scene.")},
        {TEXT("2/6  放到指定位置"), TEXT("2/6  Place the piece")},
        {TEXT("保持按住左键，拖到高亮发射轨道上"), TEXT("Keep holding LMB and move to the marked area.")},
        {TEXT("3/6  左键发射"), TEXT("3/6  Launch the piece")},
        {TEXT("松开左键放置，再次单击左键发射"), TEXT("Release to place. Click it again to launch.")},
        {TEXT("4/6  左键停止"), TEXT("4/6  Stop the piece")},
        {TEXT("构件飞行时，单击左键让它停下"), TEXT("Click the moving piece to stop it.")},
        {TEXT("5/6  按 X 删除"), TEXT("5/6  Delete mode")},
        {TEXT("按 X 进入删除模式"), TEXT("Press X to enter delete mode.")},
        {TEXT("6/6  右键删除"), TEXT("6/6  Delete the piece")},
        {TEXT("鼠标指向刚放置的构件，右键删除"), TEXT("Point at the piece and right-click to delete.")},
        {TEXT("6/6  教学完成"), TEXT("6/6  Tutorial complete")},
        {TEXT("已掌握发射与删除，继续搭出通路"), TEXT("Place and delete pieces to build a path.")},
    };
    for (TObjectIterator<UTextBlock> It; It; ++It)
    {
        UTextBlock* Text=*It;
        if(Text->GetWorld()!=World || !Text->GetPathName().Contains(TEXT("WBP_LauncherGuide04"))) continue;
        if(const FString* English=Translations.Find(Text->GetText().ToString())) Text->SetText(FText::FromString(*English));
    }
}


#include "Components/Image.h"
static void UpdateLevelNavigation(UWorld* World)
{
    FString Map=World->GetMapName();
    const int32 Prefix=Map.Find(TEXT("L_LevelT_"));
    const int32 Level=Prefix==INDEX_NONE ? 0 : FCString::Atoi(*Map.Mid(Prefix+9));
    if(Level>=1 && Level<=8)
    {
        const FString Name=FString::Printf(TEXT("Level %d"),Level);
        for(TObjectIterator<UTextBlock> It;It;++It)
            if(It->GetWorld()==World && It->GetFName()==TEXT("TXT_CurrentLevel") && It->GetPathName().Contains(TEXT("WBP_GameHUD_M50")))
                if(It->GetText().ToString()!=Name) It->SetText(FText::FromString(Name));
    }
    // Edge guidance has its own image scale; enlarging only the target marker does not affect it.
    for(TObjectIterator<UImage> It;It;++It)
        if(It->GetWorld()==World && It->GetFName()==TEXT("IMG_GoalArrow") && It->GetPathName().Contains(TEXT("WBP_GoalGuide")))
            It->SetRenderScale(FVector2D(1.2,1.2));
}

static float FollowAlpha(float Dt,float Time) { return 1.f-FMath::Exp(-3.f*Dt/FMath::Max(Time,.01f)); }
bool UM50LauncherPresentationSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{ const UWorld* W=Cast<UWorld>(Outer); return W && (W->WorldType==EWorldType::PIE || W->WorldType==EWorldType::Game); }
void UM50LauncherPresentationSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{ Super::Initialize(Collection); FWorldDelegates::OnWorldPreActorTick.AddUObject(this,&ThisClass::BeforeActors); FWorldDelegates::OnWorldPostActorTick.AddUObject(this,&ThisClass::AfterActors); EndingTicker=FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this,&ThisClass::TickEndingReturn),.1f); }
void UM50LauncherPresentationSubsystem::Deinitialize()
{ FTSTicker::GetCoreTicker().RemoveTicker(EndingTicker); FWorldDelegates::OnWorldPreActorTick.RemoveAll(this); FWorldDelegates::OnWorldPostActorTick.RemoveAll(this); Clear(); Super::Deinitialize(); }
void UM50LauncherPresentationSubsystem::BeforeActors(UWorld* World,ELevelTick,float)
{
    if (World==GetWorld()) UM50GoalGuideLibrary::SynchronizeGoalGuideTargets(World);
}
AActor* UM50LauncherPresentationSubsystem::GetPresentationActor(AActor* LogicalActor) const
{ for (const FM50LauncherVisual& V:Visuals) if (V.Source.Get()==LogicalActor) return V.Display.Get(); return nullptr; }
void UM50LauncherPresentationSubsystem::PlayActionSound(FName Action)
{
    const auto* S=GetDefault<UM50LauncherPresentationSettings>();
    if(!S->bEnableActionSounds || S->ActionSoundVolume<=0) return;
    const FM50LauncherActionSound* Cue=nullptr;
    if(Action==TEXT("DragStart")) Cue=&S->DragStartSound;
    else if(Action==TEXT("Launch")) Cue=&S->LaunchSound;
    else if(Action==TEXT("Stop")) Cue=&S->StopSound;
    else if(Action==TEXT("Wall")) Cue=&S->WallSound;
    if(Cue && Cue->Volume>0) if(USoundBase* Sound=Cue->Sound.LoadSynchronous())
    { UGameplayStatics::PlaySound2D(this,Sound,Cue->Volume*S->ActionSoundVolume,Cue->Pitch); ++SoundEventCounts.FindOrAdd(Action); }
}
void UM50LauncherPresentationSubsystem::UpdateRails()
{
    if(!RailCollection) RailCollection=LoadObject<UMaterialParameterCollection>(nullptr,TEXT("/Game/Blueprint/gameplay_04/UI/LauncherMvp_02/MPC_RailPresentation.MPC_RailPresentation"));
    if(!RailCollection) return;
    FLinearColor Lower[2]={FLinearColor(0,0,0,0),FLinearColor(0,0,0,0)}, Upper[2]={FLinearColor(0,0,0,0),FLinearColor(0,0,0,0)};
    for(TActorIterator<AActor> It(GetWorld());It;++It)
    {
        AActor* A=*It; if(!M50Launcher::ClassStarts(A,TEXT("BP_LauncherRailPreview")) || A->IsHidden()) continue;
        const float Alpha=FMath::Clamp(float(M50Launcher::Number(A,TEXT("CurrentVisibilityAlpha"))*M50Launcher::Number(A,TEXT("CurrentFlashMultiplier"),1)),0.f,2.f);
        const int32 Slot=FMath::Abs(A->GetActorForwardVector().X)>.7?0:1;
        if(Alpha<Lower[Slot].A || Alpha<=0) continue;
        FVector C,E;A->GetActorBounds(false,C,E);const FVector Min=C-E,Max=C+E;
        Lower[Slot]=FLinearColor(Min.X,Min.Y,Min.Z,Alpha);Upper[Slot]=FLinearColor(Max.X,Max.Y,Max.Z,0);
    }
    if(auto* I=GetWorld()->GetParameterCollectionInstance(RailCollection))
    { I->SetVectorParameterValue(TEXT("XMin"),Lower[0]);I->SetVectorParameterValue(TEXT("XMax"),Upper[0]);I->SetVectorParameterValue(TEXT("YMin"),Lower[1]);I->SetVectorParameterValue(TEXT("YMax"),Upper[1]); }
}
void UM50LauncherPresentationSubsystem::Clear()
{
    for (FM50LauncherVisual& V:Visuals)
    {
        if (UStaticMeshComponent* S=V.Mesh.Get()) { S->SetVisibility(V.bOriginalVisible); S->SetRenderCustomDepth(V.bOriginalDepth); S->SetCustomDepthStencilValue(V.OriginalStencil); }
        if (AActor* A=V.Display.Get()) A->Destroy();
    }
    Visuals.Empty();
    if (UWidget* Widget=DragWidget.Get()) Widget->SetRenderTransform(SavedWidgetTransform);
    DragWidget.Reset();
}
void UM50LauncherPresentationSubsystem::Discover()
{
    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        AActor* A=*It;
        const bool Ghost=M50Launcher::ClassStarts(A,TEXT("BP_LauncherWorldPreview"));
        if (!Ghost && !M50Launcher::ClassStarts(A,TEXT("BP_UILauncher")) && !M50Launcher::ClassStarts(A,TEXT("BP_ConveyorLauncher04"))) continue;
        if (Visuals.ContainsByPredicate([A](const FM50LauncherVisual& V){return V.Source.Get()==A;})) continue;
        UStaticMeshComponent* Mesh=A->FindComponentByClass<UStaticMeshComponent>();
        if (!Mesh || !Mesh->GetStaticMesh()) continue;
        FActorSpawnParameters Spawn; Spawn.ObjectFlags|=RF_Transient; Spawn.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AActor* Display=GetWorld()->SpawnActor<AActor>(AActor::StaticClass(),FTransform::Identity,Spawn);
        if (!Display) continue;
        Display->SetOwner(A); Display->Tags.Add(TEXT("M50_LauncherVisualOnly")); Display->SetActorEnableCollision(false);
        UStaticMeshComponent* Proxy=NewObject<UStaticMeshComponent>(Display,TEXT("VisualMesh"),RF_Transient);
        Display->SetRootComponent(Proxy); Display->AddInstanceComponent(Proxy); Proxy->SetMobility(EComponentMobility::Movable);
        Proxy->SetStaticMesh(Mesh->GetStaticMesh()); Proxy->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Proxy->SetGenerateOverlapEvents(false); Proxy->SetCanEverAffectNavigation(false); Proxy->SetCastShadow(Mesh->CastShadow);
        Proxy->SetRenderCustomDepth(true); Proxy->SetCustomDepthStencilValue(251); Proxy->RegisterComponent();
        FM50LauncherVisual V; V.Source=A; V.Display=Display; V.Mesh=Mesh; V.DisplayMesh=Proxy; V.bGhost=Ghost;
        V.bOriginalVisible=Mesh->IsVisible(); V.bOriginalDepth=Mesh->bRenderCustomDepth; V.OriginalStencil=Mesh->CustomDepthStencilValue;
        const FTransform T=Mesh->GetComponentTransform();
        V.Center=T.TransformPosition(Mesh->GetStaticMesh()->GetBounds().Origin); V.Rotation=T.GetRotation(); V.Scale=T.GetScale3D();
        V.LastLogicalLocation=A->GetActorLocation(); V.BirthTime=GetWorld()->GetTimeSeconds();
        if(GetWorld()->GetTimeSeconds()<.25f || A->GetGameTimeSinceCreation()>.25f)
        {V.bWasLaunched=M50Launcher::Flag(A,TEXT("bHasLaunched"));V.bWasStopped=M50Launcher::Flag(A,TEXT("bStoppedByClick"));V.bWasBlocked=M50Launcher::Flag(A,TEXT("bLaunchBlocked"));}
        if (!Ghost && GetWorld()->GetTimeSeconds()-LastGhostTime<.3 && LastGhostMesh.Get()==Mesh->GetStaticMesh())
        { V.Center=LastGhostTransform.GetLocation(); V.Rotation=LastGhostTransform.GetRotation(); V.Scale=LastGhostTransform.GetScale3D(); }
        Proxy->SetWorldTransform(T); Mesh->SetVisibility(false); Mesh->SetRenderCustomDepth(false);
        Visuals.Add(V);
    }
}
void UM50LauncherPresentationSubsystem::UpdateWidget(float Dt)
{
    UDragDropOperation* Op=UWidgetBlueprintLibrary::GetDragDroppingContent();
    if(Op && !M50Launcher::ClassStarts(Op,TEXT("BP_LauncherDragOperation"))) Op=nullptr;
    if(Op!=LastDragOperation.Get()) { if(Op) PlayActionSound(TEXT("DragStart")); LastDragOperation=Op; }
    UWidget* Widget=(Op && M50Launcher::ClassStarts(Op,TEXT("BP_LauncherDragOperation"))) ? Op->DefaultDragVisual.Get() : nullptr;
    if (Widget!=DragWidget.Get())
    {
        if (UWidget* Old=DragWidget.Get()) Old->SetRenderTransform(SavedWidgetTransform);
        DragWidget=Widget;
        if (Widget) { SavedWidgetTransform=Widget->GetRenderTransform(); MouseFollow=LastMouse=FSlateApplication::Get().GetCursorPos(); WidgetAngle=0; }
    }
    if (!Widget || !FSlateApplication::IsInitialized()) return;
    const auto* S=GetDefault<UM50LauncherPresentationSettings>();
    const FVector2D Mouse=FSlateApplication::Get().GetCursorPos();
    const float Dpi=FMath::Max(UWidgetLayoutLibrary::GetViewportScale(this),.1f);
    const FVector2D Velocity=(Mouse-LastMouse)/FMath::Max(Dt,.001f)/Dpi; LastMouse=Mouse;
    MouseFollow=FMath::Lerp(MouseFollow,Mouse,FollowAlpha(Dt,S->DragFollowTime));
    FVector2D Offset=(MouseFollow-Mouse)/Dpi;
    if (Offset.Size()>70) Offset=Offset.GetSafeNormal()*70;
    const float Desired=FMath::Clamp(float(-Velocity.X*.005),-S->DragMaxTilt,S->DragMaxTilt);
    WidgetAngle=FMath::Lerp(WidgetAngle,Desired,FollowAlpha(Dt,.12f));
    FWidgetTransform T=SavedWidgetTransform; T.Translation+=Offset; T.Angle+=WidgetAngle; Widget->SetRenderTransform(T);
}
void UM50LauncherPresentationSubsystem::AfterActors(UWorld* World,ELevelTick TickType,float Dt)
{
    if (World!=GetWorld() || !World || World->bIsTearingDown || Dt<=0) return;
    const auto* S=GetDefault<UM50LauncherPresentationSettings>();
    TranslateLauncherTutorial(World);
    // Reproject after actor/camera ticks as well, including view switches and camera blends.
    UM50GoalGuideLibrary::SynchronizeGoalGuideTargets(World,true);
    UpdateLevelNavigation(World);
    UpdateRails();
    if (!S->bEnablePresentation) { Clear(); return; }
    DiscoveryClock-=Dt; if (DiscoveryClock<=0) { Discover(); DiscoveryClock=.03f; }
    UpdateWidget(Dt);
    const double Time=World->GetTimeSeconds();
    for (int32 I=Visuals.Num()-1;I>=0;--I)
    {
        FM50LauncherVisual& V=Visuals[I]; AActor* A=V.Source.Get(); UStaticMeshComponent* Source=V.Mesh.Get();
        AActor* Display=V.Display.Get(); UStaticMeshComponent* Mesh=V.DisplayMesh.Get();
        if (!IsValid(A) || !IsValid(Source) || !IsValid(Display) || !IsValid(Mesh))
        { if (IsValid(Display)) Display->Destroy(); Visuals.RemoveAtSwap(I); continue; }
        UStaticMesh* Asset=Source->GetStaticMesh(); if (!Asset) continue;
        if (Mesh->GetStaticMesh()!=Asset) Mesh->SetStaticMesh(Asset);
        for (int32 Slot=0;Slot<Source->GetNumMaterials();++Slot) if (Mesh->GetMaterial(Slot)!=Source->GetMaterial(Slot)) Mesh->SetMaterial(Slot,Source->GetMaterial(Slot));
        Source->SetVisibility(false); Source->SetRenderCustomDepth(false);
        Display->SetActorHiddenInGame(A->IsHidden() || Source->bHiddenInGame);
        const FTransform T=Source->GetComponentTransform(); const FVector LocalCenter=Asset->GetBounds().Origin;
        const FVector Target=T.TransformPosition(LocalCenter);
        const FVector Delta=A->GetActorLocation()-V.LastLogicalLocation; V.LastLogicalLocation=A->GetActorLocation();
        if(!V.bGhost)
        {
            const bool Launched=M50Launcher::Flag(A,TEXT("bHasLaunched")), Stopped=M50Launcher::Flag(A,TEXT("bStoppedByClick")), Blocked=M50Launcher::Flag(A,TEXT("bLaunchBlocked"));
            if(Launched && !V.bWasLaunched && !Blocked && !M50Launcher::Flag(A,TEXT("bPlacementResolved"))) PlayActionSound(TEXT("Launch"));
            if(Stopped && !V.bWasStopped) PlayActionSound(TEXT("Stop"));
            if(Blocked && !V.bWasBlocked && Launched) PlayActionSound(TEXT("Wall"));
            V.bWasLaunched=Launched;V.bWasStopped=Stopped;V.bWasBlocked=Blocked;
        }
        FQuat DesiredRotation=T.GetRotation(); FVector DesiredCenter=Target;
        if (V.bGhost)
        {
            const FVector Lag=Target-V.Center;
            FRotator Tilt(FMath::Clamp(float(-Lag.X*.055),-S->DragMaxTilt,S->DragMaxTilt),0,FMath::Clamp(float(Lag.Y*.055),-S->DragMaxTilt,S->DragMaxTilt));
            DesiredRotation=T.GetRotation()*Tilt.Quaternion();
            V.Center=FMath::Lerp(V.Center,Target,FollowAlpha(Dt,S->DragFollowTime));
            V.Scale=FMath::Lerp(V.Scale,T.GetScale3D(),FollowAlpha(Dt,S->DragFollowTime));
        }
        else
        {
            const bool Pending=!M50Launcher::Flag(A,TEXT("bHasLaunched")) && !M50Launcher::Flag(A,TEXT("bPlacementResolved"));
            const bool Growing=M50Launcher::Flag(A,TEXT("bCanGrow")) && M50Launcher::Number(A,TEXT("GrowthElapsed"))<M50Launcher::Number(A,TEXT("GrowthDuration"),.5);
            const bool Moving=M50Launcher::Flag(A,TEXT("bLaunching")) && !Growing && !M50Launcher::Flag(A,TEXT("bPlacementResolved"));
            FVector DesiredOffset=FVector::ZeroVector;
            if (Pending)
            {
                const float Phase=float(Time-V.BirthTime)*S->BobFrequency*2*PI;
                DesiredOffset.Z=S->PendingLift+S->BobAmplitude*FMath::Sin(Phase);
                DesiredRotation=T.GetRotation()*FRotator(S->PendingTilt*FMath::Sin(Phase*.73f),0,S->PendingTilt*FMath::Cos(Phase*.81f)).Quaternion();
                const FVector E=Asset->GetBounds().BoxExtent*T.GetScale3D().GetAbs();
                const float RotatedZ=FMath::Abs(DesiredRotation.RotateVector(FVector(E.X,0,0)).Z)+FMath::Abs(DesiredRotation.RotateVector(FVector(0,E.Y,0)).Z)+FMath::Abs(DesiredRotation.RotateVector(FVector(0,0,E.Z)).Z);
                DesiredOffset.Z=FMath::Max(S->PendingLift,RotatedZ-float(Source->Bounds.BoxExtent.Z)+S->BobAmplitude+1.f)+S->BobAmplitude*FMath::Sin(Phase);
            }
            if (Moving)
            {
                V.FlightElapsed+=Dt;
                const float U=FMath::Clamp(V.FlightElapsed/FMath::Max(S->LaunchEaseDuration,.01f),0.f,1.f);
                // The visual lead returns to zero, while logical travel and collision stay exactly at the original speed.
                const float Curve=U*FMath::Pow(1-U,3);
                const float Lead=FMath::Min(S->MaxVisualLead,float(S->LaunchEaseStrength*M50Launcher::Number(A,TEXT("LaunchSpeed"),800)*S->LaunchEaseDuration*Curve));
                FVector Direction=Delta.GetSafeNormal();
                if (Direction.IsNearlyZero()) Direction=M50Launcher::ClassStarts(A,TEXT("BP_UILauncher_XToY")) ? FVector::YAxisVector : FVector::XAxisVector;
                if (Delta.IsNearlyZero() && M50Launcher::Flag(A,TEXT("bReverseLaunchDirection"))) Direction*=-1;
                DesiredOffset+=Direction*Lead;
            }
            const float K=FollowAlpha(Dt,Pending?S->DragFollowTime:S->SettleTime);
            // Follow logical movement immediately; only the small decorative offset eases.
            V.Offset=FMath::Lerp(V.Offset,DesiredOffset,K);
            if (Pending && Time-V.BirthTime<S->DragFollowTime*2) V.Center=FMath::Lerp(V.Center,Target+V.Offset,K);
            else V.Center=Target+V.Offset;
            V.Scale=T.GetScale3D();
        }
        V.Rotation=FQuat::Slerp(V.Rotation,DesiredRotation,FollowAlpha(Dt,V.bGhost?S->DragFollowTime:S->SettleTime)).GetNormalized();
        if(V.bGhost || (!M50Launcher::Flag(A,TEXT("bHasLaunched")) && !M50Launcher::Flag(A,TEXT("bPlacementResolved"))))
        {
            const FVector E=Asset->GetBounds().BoxExtent*V.Scale.GetAbs();
            const double HalfZ=FMath::Abs(V.Rotation.RotateVector(FVector(E.X,0,0)).Z)+FMath::Abs(V.Rotation.RotateVector(FVector(0,E.Y,0)).Z)+FMath::Abs(V.Rotation.RotateVector(FVector(0,0,E.Z)).Z);
            V.Center.Z=FMath::Max(V.Center.Z,Source->Bounds.Origin.Z-Source->Bounds.BoxExtent.Z+HalfZ+S->PreviewSurfaceClearance);
        }
        const FVector Origin=V.Center-V.Rotation.RotateVector(V.Scale*LocalCenter);
        Display->SetActorTransform(FTransform(V.Rotation,Origin,V.Scale),false,nullptr,ETeleportType::TeleportPhysics);
        if (V.bGhost && !A->IsHidden()) { LastGhostTime=Time; LastGhostMesh=Asset; LastGhostTransform=FTransform(V.Rotation,V.Center,V.Scale); }
    }
}

bool UM50LauncherPresentationSubsystem::TickEndingReturn(float)
{
 UWorld* W=GetWorld(); if(!W || W->bIsTearingDown || bEndingReturnRequested) return true;
 bool Visible=false;
 for(TActorIterator<AActor> It(W);It;++It)
 {
  if(!M50Launcher::ClassStarts(*It,TEXT("BP_T08EndingDialogue")) || !M50Launcher::Flag(*It,TEXT("bThanksVisible"))) continue;
  if(UUserWidget* Widget=Cast<UUserWidget>(M50Launcher::Object(*It,TEXT("ThanksWidget")))) Visible=Widget->IsInViewport() && Widget->IsVisible();
 }
 if(!Visible) { EndingShownAt=-1; return true; }
 const double Now=FPlatformTime::Seconds(); if(EndingShownAt<0) EndingShownAt=Now;
 if(Now-EndingShownAt>=5.0)
 {
  bEndingReturnRequested=true;
  if(APlayerController* PC=UGameplayStatics::GetPlayerController(W,0)) PC->SetPause(false);
  UGameplayStatics::OpenLevel(W,FName(TEXT("/Game/Art/Maps/L_00_Mainmenu")));
 }
 return true;
}
