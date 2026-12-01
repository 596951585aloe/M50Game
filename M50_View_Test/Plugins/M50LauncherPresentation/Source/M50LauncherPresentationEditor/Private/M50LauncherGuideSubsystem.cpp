#include "M50LauncherGuideSubsystem.h"
#include "M50LauncherPresentationSettings.h"
#include "M50LauncherReflection.h"
#include "M50GoalGuideLibrary.h"
#include "Editor.h"
#include "EditorViewportClient.h"
#include "EngineUtils.h"
#include "DrawDebugHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInstance.h"
#include "Engine/StaticMesh.h"
#include "Debug/DebugDrawService.h"
#include "Engine/Canvas.h"
#include "CanvasItem.h"
#include "SceneInterface.h"

void UM50LauncherGuideSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{ Super::Initialize(Collection); DrawHandle=UDebugDrawService::Register(TEXT("Editor"),FDebugDrawDelegate::CreateUObject(this,&ThisClass::DrawLabels)); }
void UM50LauncherGuideSubsystem::Deinitialize()
{ UDebugDrawService::Unregister(DrawHandle); RemoveGuides(); Super::Deinitialize(); }
void UM50LauncherGuideSubsystem::DrawLabels(UCanvas* Canvas,APlayerController* Player)
{
    if(!Canvas || !Canvas->SceneView || !Canvas->SceneView->Family || !Canvas->SceneView->Family->Scene || Canvas->SceneView->Family->Scene->GetWorld()!=LastWorld.Get()) return;
    const auto* Settings=GetDefault<UM50LauncherPresentationSettings>();
    if(!Settings->bShowEditorGuides || (GEditor && GEditor->PlayWorld)) return;
    for(const auto& G:Guides) for(const auto& Label:G.Labels) if(auto* T=Label.Get())
    {
        const FVector P=Canvas->Project(T->GetComponentLocation()); if(P.Z<0) continue;
        FCanvasTextItem Text(FVector2D(P.X,P.Y),T->Text,GEngine->GetSmallFont(),FLinearColor(T->TextRenderColor));
        Text.bCentreX=true; Text.Scale=FVector2D(Settings->GuideTextSize/16.f); Text.EnableShadow(FLinearColor::Black); Canvas->DrawItem(Text);
    }
}
bool UM50LauncherGuideSubsystem::IsTickable() const { return !HasAnyFlags(RF_ClassDefaultObject) && GEditor && !IsGarbageCollecting(); }
void UM50LauncherGuideSubsystem::RemoveGuides()
{
    for (FM50RailEditorGuide& G:Guides)
    {
        if (auto* C=G.Surface.Get()) C->DestroyComponent();
        for (auto& Label:G.Labels) if (auto* C=Label.Get()) C->DestroyComponent();
    }
    Guides.Empty();
}
void UM50LauncherGuideSubsystem::RefreshGuides() { RemoveGuides(); }
void UM50LauncherGuideSubsystem::Tick(float DeltaTime)
{
    if (!GEditor) return;
    UWorld* W=GEditor->GetEditorWorldContext().World();
    // Match the runtime target even when editor rail guides are disabled.
    if (W && !GEditor->PlayWorld) UM50GoalGuideLibrary::SynchronizeGoalGuideTargets(W);
    const auto* Settings=GetDefault<UM50LauncherPresentationSettings>();
    if (!W || !Settings->bShowEditorGuides || GEditor->PlayWorld)
    { if (Guides.Num()) RemoveGuides(); return; }
    if (LastWorld.Get()!=W) { RemoveGuides(); LastWorld=W; }
    for (FM50RailEditorGuide& G:Guides)
    {
        if(auto* C=G.Surface.Get()) C->SetVisibility(false);
        for(auto& Label:G.Labels) if(auto* T=Label.Get()) T->SetVisibility(false);
    }
    UMaterialInterface* Style=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Blueprint/gameplay_04/UI/LauncherMvp_02/MI_RailStyle_Overlay.MI_RailStyle_Overlay"));
    FLinearColor Tint(.28f,.62f,.86f,1);
    if (Style) Style->GetVectorParameterValue(FMaterialParameterInfo(TEXT("FillColor")),Tint);
    if (!SurfaceMaterial)
    {
        UMaterialInterface* Parent=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Blueprint/gameplay_04/UI/LauncherMvp_02/M_LauncherRailPreview.M_LauncherRailPreview"));
        if (Parent) SurfaceMaterial=UMaterialInstanceDynamic::Create(Parent,this);
    }
    if (SurfaceMaterial)
    { SurfaceMaterial->SetVectorParameterValue(TEXT("PreviewColor"),Tint); SurfaceMaterial->SetScalarParameterValue(TEXT("EmissiveStrength"),.65f); SurfaceMaterial->SetScalarParameterValue(TEXT("PreviewOpacity"),.09f); }
    FRotator Facing=FRotator::ZeroRotator;
    if (FViewport* V=GEditor->GetActiveViewport()) if (FEditorViewportClient* Client=static_cast<FEditorViewportClient*>(V->GetClient())) Facing=Client->GetViewRotation();
    const float Thick=Settings->GuideLineThickness;
    for (TActorIterator<AActor> It(W);It;++It)
    {
        AActor* Host=*It; if (!M50Launcher::ClassStarts(Host,TEXT("BP_LauncherPanelHost"))) continue;
        for (bool bX : {false,true})
        {
            FStructProperty* Config=CastField<FStructProperty>(M50Launcher::Property(Host->GetClass(),bX?TEXT("RailConfig_X"):TEXT("RailConfig_Y")));
            if (!Config) continue;
            const void* Data=Config->ContainerPtrToValuePtr<void>(Host);
            if (!M50Launcher::Flag(Config->Struct,Data,TEXT("bEnabled"))) continue;
            AActor* Start=Cast<AActor>(M50Launcher::Object(Config->Struct,Data,TEXT("StartRef")));
            AActor* End=Cast<AActor>(M50Launcher::Object(Config->Struct,Data,TEXT("EndRef")));
            if (!IsValid(Start)||!IsValid(End)) continue;
            FM50RailEditorGuide* Found=Guides.FindByPredicate([Host,bX](const FM50RailEditorGuide& G){return G.Host.Get()==Host&&G.bX==bX;});
            if (!Found)
            {
                FM50RailEditorGuide G;G.Host=Host;G.bX=bX;
                UStaticMeshComponent* C=NewObject<UStaticMeshComponent>(Host,NAME_None,RF_Transient|RF_TextExportTransient|RF_DuplicateTransient);
                C->bIsEditorOnly=true;C->SetIsVisualizationComponent(true);C->SetMobility(EComponentMobility::Movable);C->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube")));
                C->SetCollisionEnabled(ECollisionEnabled::NoCollision);C->SetGenerateOverlapEvents(false);C->SetCanEverAffectNavigation(false);C->SetCastShadow(false);C->SetHiddenInGame(true);
                if(SurfaceMaterial) C->SetMaterial(0,SurfaceMaterial);C->RegisterComponentWithWorld(W);G.Surface=C;
                for(int32 I=0;I<4;++I)
                {
                    UTextRenderComponent* T=NewObject<UTextRenderComponent>(Host,NAME_None,RF_Transient|RF_TextExportTransient|RF_DuplicateTransient);
                    T->bIsEditorOnly=true;T->SetIsVisualizationComponent(true);T->SetHiddenInGame(true);T->SetHorizontalAlignment(EHTA_Center);T->RegisterComponentWithWorld(W);G.Labels.Add(T);
                }
                Guides.Add(G);Found=&Guides.Last();
            }
            const FVector A=Start->GetActorLocation(), B=End->GetActorLocation(), Along=(B-A).GetSafeNormal();
            const float Length=FVector::Distance(A,B), Inset=M50Launcher::Number(Config->Struct,Data,TEXT("EndInset"),50);
            const float HalfWidth=M50Launcher::Number(Config->Struct,Data,TEXT("MaxSnapDistance"),150);
            const float Height=FMath::Max(1.f,float(M50Launcher::Number(Host,TEXT("RailPreviewThickness"),80)));
            const FVector Across=bX?FVector::YAxisVector:FVector::XAxisVector;
            const FVector Mid=(A+B)*.5, Center=Mid-FVector(0,0,Height*.5);
            const FVector Half=bX?FVector(FMath::Max(1.f,Length*.5f-Inset),HalfWidth,Height*.5f):FVector(HalfWidth,FMath::Max(1.f,Length*.5f-Inset),Height*.5f);
            const bool Reverse=M50Launcher::Flag(Config->Struct,Data,TEXT("ReverseLaunchDirection"));
            const FVector Shoot=(bX?FVector::YAxisVector:FVector::XAxisVector)*(Reverse?-1:1);
            if(auto* C=Found->Surface.Get()) { C->SetVisibility(true); C->SetWorldTransform(FTransform(FQuat::Identity,Center,Half/50)); }
            DrawDebugBox(W,Center,Half,Tint.ToFColor(true),false,0,SDPG_Foreground,Thick);
            DrawDebugLine(W,A,B,FColor::Yellow,false,0,SDPG_Foreground,Thick);
            DrawDebugSphere(W,A,12,8,FColor::Cyan,false,0,SDPG_Foreground,Thick);
            DrawDebugSphere(W,B,12,8,FColor::Cyan,false,0,SDPG_Foreground,Thick);
            UObject* Preset=M50Launcher::Object(Host,TEXT("LevelSupplyPreset")); UStaticMesh* Piece=nullptr;FVector Scale(1);
            if(Preset)
            {
                if(FArrayProperty* Pieces=CastField<FArrayProperty>(M50Launcher::Property(Preset->GetClass(),TEXT("Pieces"))))
                {
                    FScriptArrayHelper Values(Pieces,Pieces->ContainerPtrToValuePtr<void>(Preset));
                    if(Values.Num()>0) if(FObjectPropertyBase* Inner=CastField<FObjectPropertyBase>(Pieces->Inner))
                    {
                        UObject* D=Inner->GetObjectPropertyValue(Values.GetRawPtr(0));Piece=Cast<UStaticMesh>(M50Launcher::Object(D,TEXT("PieceMesh")));
                        if(D) if(FStructProperty* S=CastField<FStructProperty>(M50Launcher::Property(D->GetClass(),TEXT("InitialScale")))) Scale=*S->ContainerPtrToValuePtr<FVector>(D);
                    }
                }
            }
            FVector PieceHalf(50);
            if(Piece) PieceHalf=Piece->GetBounds().BoxExtent*Scale.GetAbs();
            DrawDebugBox(W,Mid+FVector(0,0,PieceHalf.Z),PieceHalf,FColor::Green,false,0,SDPG_Foreground,Thick);
            DrawDebugDirectionalArrow(W,Mid+FVector(0,0,PieceHalf.Z),Mid+Shoot*300+FVector(0,0,PieceHalf.Z),50,FColor::Orange,false,0,SDPG_Foreground,Thick*2);
            const float AlongHalf=bX?PieceHalf.X:PieceHalf.Y;
            if(Length>2*(Inset+AlongHalf)) DrawDebugLine(W,A+Along*(Inset+AlongHalf)+FVector(0,0,4),B-Along*(Inset+AlongHalf)+FVector(0,0,4),FColor::Green,false,0,SDPG_Foreground,Thick*2);
            const TCHAR* Axis=bX?TEXT("X"):TEXT("Y");const TCHAR* LaunchAxis=bX?TEXT("Y"):TEXT("X");
            FString Texts[4]={
                FString::Printf(TEXT("%s rail | L %.0f W %.0f H %.0f cm"),Axis,Length-2*Inset,HalfWidth*2,Height),
                FString::Printf(TEXT("TOP / BOTTOM Z %.1f"),Mid.Z),
                FString::Printf(TEXT("SHOOT %s%s"),Reverse?TEXT("-"):TEXT("+"),LaunchAxis),
                FString::Printf(TEXT("Fill RGB %.2f %.2f %.2f"),Tint.R,Tint.G,Tint.B)};
            FVector Locations[4]={Mid+Across*(HalfWidth+90)+FVector(0,0,80),A+FVector(0,0,100),Mid+Shoot*340+FVector(0,0,100),Mid-Across*(HalfWidth+110)+FVector(0,0,70)};
            for(int32 I=0;I<4;++I) if(auto* T=Found->Labels[I].Get())
            {T->SetVisibility(false);T->SetText(FText::FromString(Texts[I]));T->SetTextRenderColor(I==2?FColor::Orange:FColor::White);T->SetWorldSize(Settings->GuideTextSize);T->SetWorldLocationAndRotation(Locations[I],Facing+FRotator(0,180,0));}
        }
    }
    for(int32 I=Guides.Num()-1;I>=0;--I) if(!Guides[I].Host.IsValid()) Guides.RemoveAtSwap(I);
}
