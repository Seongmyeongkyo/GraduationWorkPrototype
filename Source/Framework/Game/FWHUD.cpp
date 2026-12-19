#include "Game/FWHUD.h"
#include "Game/FWPlayerController.h"
#include "UI/HUD/FWMiniMapWidget.h"
#include "UI/HUD/FWMiniMapDataCollector.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Engine/Canvas.h"
#include "Engine/Texture2D.h"

void AFWHUD::DrawHUD()
{
	Super::DrawHUD();

	if (FFWMiniMapDataCollector::GetRenderMode() == EFWMiniMapRenderMode::HUD) {
		DrawMiniMap();
	}
}

void AFWHUD::DrawMiniMap()
{
	AFWPlayerController* PC = Cast<AFWPlayerController>(PlayerOwner);
	UFWMiniMapWidget* MiniMap = PC ? PC->GetMiniMapWidget() : nullptr;
	if (!MiniMap || !Canvas) {
		return;
	}

	// 미니맵 이미지가 차지하는 뷰포트 픽셀 영역 (UMG 레이아웃을 그대로 사용)
	FVector2D Pos, Size;
	if (!MiniMap->GetMiniMapViewportRect(Pos, Size)) {
		return;
	}

	const FFWMiniMapView View = MiniMap->MakeView();

	// 1) 배경: RT_MiniMap 텍스처를 직접 그림
	//    M_MiniMap(UI 도메인)을 DrawMaterial 로 그리면 캔버스가 3D 메시 패스(BasePass)로 처리하는데,
	//    UI 머티리얼은 그 경로의 PSO 사전 캐싱에서 제외되어 배경이 그려지지 않거나 사라질 수 있음.
	//    SceneCapture(SCS_FinalColorLDR)의 알파는 믿을 수 없으므로 불투명으로 그림.
	if (UTexture* MapTexture = MiniMap->GetMiniMapTexture()) {
		DrawTexture(MapTexture, Pos.X, Pos.Y, Size.X, Size.Y, 0.f, 0.f, 1.f, 1.f, FLinearColor::White, BLEND_Opaque);
	}
	else if (MiniMap->MiniMapMaterial) {
		DrawMaterial(MiniMap->MiniMapMaterial, Pos.X, Pos.Y, Size.X, Size.Y, 0.f, 0.f, 1.f, 1.f);	// 텍스처를 못 찾았을 때만
	}

	FFWMiniMapDataCollector::Collect(PC, View, Frame);

	// HUD 는 픽셀 좌표라 DPI 배율을 직접 곱해야 Slate 방식과 크기가 같아짐
	const float DPIScale = UWidgetLayoutLibrary::GetViewportScale(this);
	auto ToScreen = [&Pos, &Size](const FVector2D& UV) { return Pos + UV * Size; };

	// 2) 경로선
	for (int32 i = 0; i + 1 < Frame.PathUVs.Num(); ++i) {
		const FVector2D A = ToScreen(Frame.PathUVs[i]);
		const FVector2D B = ToScreen(Frame.PathUVs[i + 1]);
		DrawLine(A.X, A.Y, B.X, B.Y, View.LineColor, View.LineThickness * DPIScale);
	}

	// 3) 아이콘 (Collector 가 내 아이콘을 마지막에 넣었으므로 맨 위에 그려짐)
	const FVector2D IconPx = View.IconSize * DPIScale;
	for (const FFWMiniMapIcon& Icon : Frame.Icons) {
		if (Icon.UV.X < 0.f || Icon.UV.X > 1.f || Icon.UV.Y < 0.f || Icon.UV.Y > 1.f) {
			continue;	// HUD 는 클리핑이 없으므로 직접 걸러냄
		}
		const FVector2D TopLeft = ToScreen(Icon.UV) - IconPx * 0.5f;
		if (Icon.Texture) {
			DrawTexture(Icon.Texture, TopLeft.X, TopLeft.Y, IconPx.X, IconPx.Y, 0.f, 0.f, 1.f, 1.f, Icon.Tint);
		}
		else {
			DrawRect(Icon.Tint, TopLeft.X, TopLeft.Y, IconPx.X, IconPx.Y);
		}
	}
}