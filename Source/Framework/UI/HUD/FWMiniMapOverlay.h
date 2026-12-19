#pragma once
#include "CoreMinimal.h"
#include "Components/Widget.h"
#include "UI/HUD/FWMiniMapTypes.h"
#include "FWMiniMapOverlay.generated.h"

class SFWMiniMapOverlay;

/** WBP 디자이너 팔레트에 나오는 Slate 미니맵 오버레이 **/
UCLASS()
class FRAMEWORK_API UFWMiniMapOverlay : public UWidget
{
	GENERATED_BODY()

public:
	UFWMiniMapOverlay();

	void SetData(const FFWMiniMapFrame& Frame, const FFWMiniMapView& View);

	virtual void ReleaseSlateResources(bool bReleaseChildren) override;

#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override { return NSLOCTEXT("FW", "MiniMap", "FW MiniMap"); }
#endif

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	TSharedPtr<SFWMiniMapOverlay> MyOverlay;
};