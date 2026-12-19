#pragma once
#include "CoreMinimal.h"

class UTexture2D;

/** 미니맵을 그리는 방식 (콘솔 변수 fw.MiniMap.RenderMode) **/
enum class EFWMiniMapRenderMode : uint8
{
	Slate,	// 0: 커스텀 Slate OnPaint
	HUD		// 1: AHUD::DrawHUD (UCanvas)
};

/** 좌표계 + 표시 스타일. 두 방식이 같은 값을 쓰도록 UFWMiniMapWidget 한 곳에서 만듦 **/
struct FFWMiniMapView
{
	FVector2D Center = FVector2D::ZeroVector;
	float WorldSize = 11200.f;
	UTexture2D* DefaultIcon = nullptr;
	FLinearColor LocalTint = FLinearColor(1.f, 0.85f, 0.2f);
	FLinearColor OtherTint = FLinearColor::White;
	FVector2D IconSize = FVector2D(20.f, 20.f);	// Slate 단위 (DPI 1.0 기준)
	FLinearColor LineColor = FLinearColor::White;
	float LineThickness = 2.f;
};

struct FFWMiniMapIcon
{
	FVector2D UV = FVector2D::ZeroVector;	// 0~1, 미니맵 이미지 기준
	UTexture2D* Texture = nullptr;			// 수명은 소유자(위젯 DefaultIcon, 캐릭터 데이터)가 관리
	FLinearColor Tint = FLinearColor::White;
	bool bIsLocal = false;
};

struct FFWMiniMapFrame
{
	TArray<FFWMiniMapIcon> Icons;	// 내 아이콘은 마지막(맨 위)
	TArray<FVector2D> PathUVs;		// 내 캐릭터 -> 목적지 경로
	void Reset() { Icons.Reset(); PathUVs.Reset(); }
};