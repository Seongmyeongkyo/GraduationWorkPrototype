// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUD/FWMiniMapWidget.h"
#include "Components/Image.h"
#include "Game/FWPlayerController.h"
#include "Materials/MaterialInterface.h"
#include "UI/HUD/FWMiniMapOverlay.h"
#include "UI/HUD/FWMiniMapDataCollector.h"
#include "Blueprint/SlateBlueprintLibrary.h"

bool UFWMiniMapWidget::Initialize()
{
	if (!Super::Initialize()) {
		return false;
	}
	
    // MiniMap Material을 브러시로 세팅
    if (MiniMapImage && MiniMapMaterial) {
        MiniMapImage->SetBrushFromMaterial(MiniMapMaterial);
    }

    // MiniMapImage를 클릭 가능하게 설정
    if (MiniMapImage) {
        MiniMapImage->SetVisibility(ESlateVisibility::Visible);
    }

    // 위젯 자체와 루트 패널은 클릭 통과, 미니맵 이미지만 마우스를 받음
    SetVisibility(ESlateVisibility::SelfHitTestInvisible);
    if (UWidget* RootPanel = GetRootWidget()) {
        RootPanel->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
    }
    return true;

}

FReply UFWMiniMapWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if (!bEnableClickToMove) {
        return FReply::Unhandled();
    }

    if (InMouseEvent.GetEffectingButton() != EKeys::RightMouseButton) {
        return FReply::Unhandled();
    }

    if (!MiniMapImage) {
        return FReply::Unhandled();
    }

    //실제 MiniMapImage 의 지오메트리 사용 (위젯 전체가 아니라)
    const FGeometry ImageGeometry = MiniMapImage->GetCachedGeometry();
    const FVector2D ScreenPosition = InMouseEvent.GetScreenSpacePosition();
    const FVector2D LocalPosition = ImageGeometry.AbsoluteToLocal(ScreenPosition);
    const FVector2D Size = ImageGeometry.GetLocalSize();

    if (Size.X <= 0.f || Size.Y <= 0.f) {
        return FReply::Unhandled();
    }

    //클릭이 실제 이미지 영역 밖이면 무시 (게임으로 이벤트 전달)
    if (LocalPosition.X < 0.f || LocalPosition.X > Size.X ||
        LocalPosition.Y < 0.f || LocalPosition.Y > Size.Y)
    {
        return FReply::Unhandled();
    }

    // 정규화
    const float u = LocalPosition.X / Size.X;
    const float v = LocalPosition.Y / Size.Y;

    // 월드 좌표 매핑
    const float WorldY = MiniMapCenter.Y + (u - 0.5f) * MiniMapWorldSize;
    const float WorldX = MiniMapCenter.X - (v - 0.5f) * MiniMapWorldSize;
    const FVector WorldPosition(WorldX, WorldY, 0.f);

    if (AFWPlayerController* PC = Cast<AFWPlayerController>(GetOwningPlayer())) {
        PC->MoveToWorldLocation(WorldPosition);
    }

    return FReply::Handled();

}

UTexture* UFWMiniMapWidget::GetMiniMapTexture() const
{
	if (MiniMapTexture) {
		return MiniMapTexture;
	}

	UTexture* ParameterTexture = nullptr;
	if (MiniMapMaterial && !MiniMapTextureParameterName.IsNone()) {
		MiniMapMaterial->GetTextureParameterValue(FMaterialParameterInfo(MiniMapTextureParameterName), ParameterTexture);
	}
	return ParameterTexture;
}

FFWMiniMapView UFWMiniMapWidget::MakeView() const
{
	FFWMiniMapView View;
	View.Center = MiniMapCenter;
	View.WorldSize = MiniMapWorldSize;
	View.DefaultIcon = DefaultIcon;
	View.LocalTint = LocalIconTint;
	View.OtherTint = OtherIconTint;
	View.IconSize = IconSize;
	View.LineColor = PathLineColor;
	View.LineThickness = PathLineThickness;
	return View;
}

void UFWMiniMapWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const EFWMiniMapRenderMode Mode = FFWMiniMapDataCollector::GetRenderMode();
	if (!bRenderModeApplied || Mode != AppliedRenderMode) {
		ApplyRenderMode(Mode);
	}

	// HUD 모드는 AFWHUD::DrawHUD 가 직접 수집하고 그림
	if (Mode != EFWMiniMapRenderMode::Slate || !IconOverlay) {
		return;
	}

	if (const AFWPlayerController* PC = Cast<AFWPlayerController>(GetOwningPlayer())) {
		const FFWMiniMapView View = MakeView();
		FFWMiniMapDataCollector::Collect(PC, View, SlateFrame);
		IconOverlay->SetData(SlateFrame, View);
	}
}

void UFWMiniMapWidget::ApplyRenderMode(EFWMiniMapRenderMode Mode)
{
	const bool bHUD = (Mode == EFWMiniMapRenderMode::HUD);

	// HUD 는 UMG 아래에 그려지므로 이미지를 투명하게. Visible 은 유지 -> 우클릭 이동 그대로
	if (MiniMapImage) {
		MiniMapImage->SetRenderOpacity(bHUD ? 0.f : 1.f);
	}
	if (IconOverlay) {
		IconOverlay->SetVisibility(bHUD ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}

	AppliedRenderMode = Mode;
	bRenderModeApplied = true;
}

bool UFWMiniMapWidget::GetMiniMapViewportRect(FVector2D& OutPixelPos, FVector2D& OutPixelSize) const
{
	if (!MiniMapImage) {
		return false;
	}

	const FGeometry& Geometry = MiniMapImage->GetCachedGeometry();
	const FVector2D LocalSize = Geometry.GetLocalSize();
	if (LocalSize.X <= 0.f || LocalSize.Y <= 0.f) {
		return false;
	}

	UObject* WorldContext = const_cast<UFWMiniMapWidget*>(this);
	FVector2D PixelTopLeft, PixelBottomRight, Unused;
	USlateBlueprintLibrary::LocalToViewport(WorldContext, Geometry, FVector2D::ZeroVector, PixelTopLeft, Unused);
	USlateBlueprintLibrary::LocalToViewport(WorldContext, Geometry, LocalSize, PixelBottomRight, Unused);

	OutPixelPos = PixelTopLeft;
	OutPixelSize = PixelBottomRight - PixelTopLeft;
	return true;
}


