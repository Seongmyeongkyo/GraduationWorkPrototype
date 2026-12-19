// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/HUD/FWMiniMapTypes.h"
#include "FWMiniMapWidget.generated.h"

class UImage;
class UMaterialInterface;
class UTexture;
class UTexture2D;
class UFWMiniMapOverlay;

/**
 * 
 */
UCLASS(Abstract, BlueprintType, Blueprintable)
class FRAMEWORK_API UFWMiniMapWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual bool Initialize() override;

	virtual FReply NativeOnMouseButtonDown(
		const FGeometry& InGeometry,
		const FPointerEvent& InMouseEvent) override;

	/** BP가 반드시 이 이름의 Image Widget을 참조해야함 **/
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> MiniMapImage;

	/** RT_MiniMap을 샘플링하는 Material. Class Defaults 에서 M_MiniMap 지정 **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap")
	TObjectPtr<UMaterialInterface> MiniMapMaterial;

	/**
	 * HUD 방식 배경으로 직접 그릴 텍스처(RT_MiniMap).
	 * 비워 두면 MiniMapMaterial 의 MiniMapTextureParameterName 파라미터 값을 사용
	 * (UI 도메인 머티리얼은 HUD 캔버스에서 안정적으로 그려지지 않아 텍스처를 직접 그림)
	 **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap")
	TObjectPtr<UTexture> MiniMapTexture;

	/** MiniMapTexture 가 비었을 때 MiniMapMaterial 에서 읽을 텍스처 파라미터 이름 **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap")
	FName MiniMapTextureParameterName = TEXT("MiniMapTexture");

	/** HUD 방식 배경 텍스처: MiniMapTexture, 없으면 MiniMapMaterial 의 텍스처 파라미터 **/
	UTexture* GetMiniMapTexture() const;

	/** MiniMap이 담당하는 월드 중심 좌표 **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap")
	FVector2D MiniMapCenter = FVector2D::ZeroVector;

	/** MiniMap이 담당하는 월드 크기 = SceneCapture의 Ortho Width **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap")
	float MiniMapWorldSize = 11200.f;

	/** MiniMap UI 우클릭 이벤트 (캐릭터 이동) **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap")
	bool bEnableClickToMove = true;

	/** Slate 방식 오버레이. Optional 이라 WBP에 아직 없어도 컴파일 오류 없음 **/
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UFWMiniMapOverlay> IconOverlay;

	/** 캐릭터 아이콘 (캐릭터 이미지가 정해지기 전 임시 아이콘) **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap|Icon")
	TObjectPtr<UTexture2D> DefaultIcon;

	/** 아이콘 크기 (Slate 단위, DPI 1.0 기준) **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap|Icon")
	FVector2D IconSize = FVector2D(20.f, 20.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap|Icon")
	FLinearColor LocalIconTint = FLinearColor(1.f, 0.85f, 0.2f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap|Icon")
	FLinearColor OtherIconTint = FLinearColor::White;

	/** 이동 경로선 색 **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap|Path")
	FLinearColor PathLineColor = FLinearColor::White;

	/** 이동 경로선 두께 (Slate 단위) **/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap|Path", meta = (ClampMin = "0.5"))
	float PathLineThickness = 2.f;

	/** 좌표계 + 표시 스타일 (Slate / HUD 방식 공통) **/
	FFWMiniMapView MakeView() const;

	/** HUD 방식용: MiniMapImage 가 차지하는 뷰포트 픽셀 영역 **/
	bool GetMiniMapViewportRect(FVector2D& OutPixelPos, FVector2D& OutPixelSize) const;

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	/** 렌더 모드에 맞춰 MiniMapImage 투명도와 IconOverlay 표시를 바꿈 **/
	void ApplyRenderMode(EFWMiniMapRenderMode Mode);

	FFWMiniMapFrame SlateFrame;
	EFWMiniMapRenderMode AppliedRenderMode = EFWMiniMapRenderMode::Slate;
	bool bRenderModeApplied = false;
};
