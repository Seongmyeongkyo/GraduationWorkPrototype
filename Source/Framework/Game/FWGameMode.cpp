// Copyright Epic Games, Inc. All Rights Reserved.

#include "Game/FWGameMode.h"
#include "Character/FWCharacter.h"
#include "Game/FWPlayerController.h"
#include "Game/FWHUD.h"

AFWGameMode::AFWGameMode()
{
	DefaultPawnClass = AFWCharacter::StaticClass();
	PlayerControllerClass = AFWPlayerController::StaticClass();
	HUDClass = AFWHUD::StaticClass();	// 미니맵 HUD 방식(fw.MiniMap.RenderMode 1)
}
