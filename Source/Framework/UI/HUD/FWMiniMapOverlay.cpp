#include "UI/HUD/FWMiniMapOverlay.h"
#include "UI/HUD/SFWMiniMapOverlay.h"

UFWMiniMapOverlay::UFWMiniMapOverlay()
{
	SetVisibility(ESlateVisibility::HitTestInvisible);	// 우클릭은 아래 MiniMapImage 가 받음
	SetClipping(EWidgetClipping::ClipToBounds);			// 가장자리 아이콘이 미니맵 밖으로 나가지 않게
}

TSharedRef<SWidget> UFWMiniMapOverlay::RebuildWidget()
{
	MyOverlay = SNew(SFWMiniMapOverlay);
	return MyOverlay.ToSharedRef();
}

void UFWMiniMapOverlay::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	MyOverlay.Reset();
}

void UFWMiniMapOverlay::SetData(const FFWMiniMapFrame& Frame, const FFWMiniMapView& View)
{
	if (MyOverlay.IsValid()) {
		MyOverlay->SetData(Frame, View);
	}
}