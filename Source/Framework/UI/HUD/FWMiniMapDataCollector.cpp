#include "UI/HUD/FWMiniMapDataCollector.h"
#include "Game/FWPlayerController.h"
#include "Character/FWCharacter.h"
#include "EngineUtils.h"
#include "HAL/IConsoleManager.h"

static TAutoConsoleVariable<int32> CVarMiniMapRenderMode(
	TEXT("fw.MiniMap.RenderMode"), 0,
	TEXT("미니맵 그리기 방식. 0 = Slate OnPaint, 1 = AHUD DrawHUD"));

EFWMiniMapRenderMode FFWMiniMapDataCollector::GetRenderMode()
{
	return CVarMiniMapRenderMode.GetValueOnGameThread() == 1
		? EFWMiniMapRenderMode::HUD : EFWMiniMapRenderMode::Slate;
}

FVector2D FFWMiniMapDataCollector::WorldToUV(const FVector& World, const FFWMiniMapView& View)
{
	// 기존: WorldY = CenterY + (u-0.5)*Size,  WorldX = CenterX - (v-0.5)*Size
	const float U = (World.Y - View.Center.Y) / View.WorldSize + 0.5f;
	const float V = 0.5f - (World.X - View.Center.X) / View.WorldSize;
	return FVector2D(U, V);
}

UTexture2D* FFWMiniMapDataCollector::ResolveIcon(const AFWCharacter* /*Character*/, const FFWMiniMapView& View)
{
	// TODO: Character->CharacterId 로 FFWCharacterSelectData(Portrait 또는 MiniMapIcon)를 찾아 반환
	return View.DefaultIcon;
}

void FFWMiniMapDataCollector::Collect(const AFWPlayerController* PC, const FFWMiniMapView& View, FFWMiniMapFrame& Out)
{
	Out.Reset();

	UWorld* World = PC ? PC->GetWorld() : nullptr;
	if (!World || View.WorldSize <= 0.f) {
		return;
	}

	// 1) 캐릭터 아이콘 (내 아이콘은 마지막에 넣어 맨 위에 그림)
	const APawn* LocalPawn = PC->GetPawn();
	FFWMiniMapIcon LocalIcon;
	bool bHasLocal = false;

	for (TActorIterator<AFWCharacter> It(World); It; ++It) {
		const AFWCharacter* Character = *It;
		if (Character->IsHidden()) {
			continue;	// 부시: HandlePlayerVisibility 가 SetActorHiddenInGame 한 적은 미니맵에서도 숨김
		}

		FFWMiniMapIcon Icon;
		Icon.UV = WorldToUV(Character->GetActorLocation(), View);
		Icon.Texture = ResolveIcon(Character, View);
		Icon.bIsLocal = (Character == LocalPawn);
		Icon.Tint = Icon.bIsLocal ? View.LocalTint : View.OtherTint;

		if (Icon.bIsLocal) { LocalIcon = Icon; bHasLocal = true; }
		else { Out.Icons.Add(Icon); }
	}
	if (bHasLocal) {
		Out.Icons.Add(LocalIcon);
	}

	// 2) 내 이동 경로 (맵 우클릭, 미니맵 우클릭 모두 SetMoveDestination 으로 모임)
	for (const FVector& Point : PC->GetMovePathPoints()) {
		Out.PathUVs.Add(WorldToUV(Point, View));
	}
}