// Copyright Epic Games, Inc. All Rights Reserved.

#include "FWCharacterMovementComponent.h"
#include "GameFramework/Character.h"

void UFWCharacterMovementComponent::CalcVelocity(float DeltaTime, float Friction, bool bFluid, float BrakingDeceleration)
{
	if (IsMovingOnGround() && HasValidData() && DeltaTime >= MIN_TICK_TIME && !HasAnimRootMotion()
		&& CharacterOwner->GetLocalRole() != ROLE_SimulatedProxy)
	{
		const FVector Direction = (bHasRequestedVelocity ? RequestedVelocity : Acceleration).GetSafeNormal2D();
		// 방향 * 최고 속도로 이동. 가속과 관성은 무시
		const FVector GroundVelocity = Direction * GetMaxSpeed();
		Velocity.X = GroundVelocity.X;
		Velocity.Y = GroundVelocity.Y;
	}

	// 마지막 경로 구간의 남은 거리 제한은 엔진에서 처리
	Super::CalcVelocity(DeltaTime, Friction, bFluid, BrakingDeceleration);
}
