#include "UI/HUD/SFWMiniMapOverlay.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"
#include "Engine/Texture2D.h"

void SFWMiniMapOverlay::SetData(const FFWMiniMapFrame& InFrame, const FFWMiniMapView& InView)
{
	Frame = InFrame;
	View = InView;

	// 브러시는 OnPaint(const) 밖에서 미리 만들어 둠
	for (const FFWMiniMapIcon& Icon : Frame.Icons) {
		if (Icon.Texture && !BrushCache.Contains(Icon.Texture)) {
			FSlateBrush& Brush = BrushCache.Add(Icon.Texture);
			Brush.SetResourceObject(Icon.Texture);
			Brush.DrawAs = ESlateBrushDrawType::Image;
			Brush.ImageSize = View.IconSize;
		}
	}

	// 데이터가 바뀌었을 때만 다시 그리기 요청 (Global Invalidation 사용 시 효과가 큼)
	Invalidate(EInvalidateWidgetReason::Paint);
}

int32 SFWMiniMapOverlay::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry,
	const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements,
	int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	const FVector2f Size = AllottedGeometry.GetLocalSize();
	const FLinearColor ParentTint = InWidgetStyle.GetColorAndOpacityTint();

	// 1) 경로선 (아이콘 아래 레이어)
	const int32 PathLayer = LayerId;
	if (Frame.PathUVs.Num() >= 2) {
		TArray<FVector2f> Points;
		Points.Reserve(Frame.PathUVs.Num());
		for (const FVector2D& UV : Frame.PathUVs) {
			Points.Add(FVector2f(UV) * Size);
		}
		FSlateDrawElement::MakeLines(OutDrawElements, PathLayer, AllottedGeometry.ToPaintGeometry(),
			MoveTemp(Points), ESlateDrawEffect::None, View.LineColor * ParentTint,
			/*bAntialias*/ true, View.LineThickness);
	}

	// 2) 아이콘 (다른 플레이어 = PathLayer+1, 나 = PathLayer+2)
	const FSlateBrush* Fallback = FCoreStyle::Get().GetBrush("GenericWhiteBox");
	const FVector2f IconSize(View.IconSize);

	for (const FFWMiniMapIcon& Icon : Frame.Icons) {
		if (Icon.UV.X < 0.f || Icon.UV.X > 1.f || Icon.UV.Y < 0.f || Icon.UV.Y > 1.f) {
			continue;
		}
		const FSlateBrush* Found = Icon.Texture ? BrushCache.Find(Icon.Texture) : nullptr;
		const FVector2f TopLeft = FVector2f(Icon.UV) * Size - IconSize * 0.5f;

		FSlateDrawElement::MakeBox(OutDrawElements,
			Icon.bIsLocal ? PathLayer + 2 : PathLayer + 1,
			AllottedGeometry.ToPaintGeometry(IconSize, FSlateLayoutTransform(TopLeft)),
			Found ? Found : Fallback, ESlateDrawEffect::None, Icon.Tint * ParentTint);
	}

	return PathLayer + 2;
}