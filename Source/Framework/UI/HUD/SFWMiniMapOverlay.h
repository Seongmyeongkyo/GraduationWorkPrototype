#pragma once
#include "CoreMinimal.h"
#include "Widgets/SLeafWidget.h"
#include "UI/HUD/FWMiniMapTypes.h"

/** 미니맵 이미지 위에 경로선과 아이콘을 직접 그리는 Slate 위젯 **/
class FRAMEWORK_API SFWMiniMapOverlay : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(SFWMiniMapOverlay) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs) {}

	void SetData(const FFWMiniMapFrame& InFrame, const FFWMiniMapView& InView);

protected:
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry,
		const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements,
		int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

	/** Overlay 슬롯을 꽉 채우므로 원하는 크기는 의미 없음 **/
	virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(1.f, 1.f); }

private:
	FFWMiniMapFrame Frame;
	FFWMiniMapView View;

	/** 텍스처마다 브러시 하나. 같은 브러시 + 같은 레이어면 Slate 가 한 번에 묶어 그림(배칭) **/
	TMap<TWeakObjectPtr<UTexture2D>, FSlateBrush> BrushCache;
};