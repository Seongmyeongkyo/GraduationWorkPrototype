#pragma once
#include "CoreMinimal.h"
#include "UI/HUD/FWMiniMapTypes.h"

class AFWPlayerController;
class AFWCharacter;

struct FRAMEWORK_API FFWMiniMapDataCollector
{
	static EFWMiniMapRenderMode GetRenderMode();

	/** 기존 우클릭 이동의 UV→월드 변환을 반대로 계산 **/
	static FVector2D WorldToUV(const FVector& WorldLocation, const FFWMiniMapView& View);

	static void Collect(const AFWPlayerController* PC, const FFWMiniMapView& View, FFWMiniMapFrame& OutFrame);

private:
	/** 캐릭터 이미지 교체 지점. 지금은 DefaultIcon, 캐릭터 확정 후 CharacterId → 데이터 테이블로 변경 **/
	static UTexture2D* ResolveIcon(const AFWCharacter* Character, const FFWMiniMapView& View);
};