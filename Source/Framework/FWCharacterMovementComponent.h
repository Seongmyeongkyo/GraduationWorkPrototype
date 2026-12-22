// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "FWCharacterMovementComponent.generated.h"

/** 지상에서는 가속이나 관성 없이 이동 명령에 따라 최대 속력으로 이동하거나 정지한다. */
UCLASS()
class FRAMEWORK_API UFWCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	virtual void CalcVelocity(float DeltaTime, float Friction, bool bFluid, float BrakingDeceleration) override;
};
