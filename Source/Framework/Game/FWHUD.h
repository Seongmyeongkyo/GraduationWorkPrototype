#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "UI/HUD/FWMiniMapTypes.h"
#include "FWHUD.generated.h"

UCLASS()
class FRAMEWORK_API AFWHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

private:
	void DrawMiniMap();

	FFWMiniMapFrame Frame;
};