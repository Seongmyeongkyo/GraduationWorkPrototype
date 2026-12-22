// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/FWAnimInstance.h"
#include "Character/FWCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"

void UFWAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	OwningCharacter = Cast<AFWCharacter>(TryGetPawnOwner());
}

void UFWAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	// 초기화 시점 폰 없을 경우 방지용
	if (!OwningCharacter) {
		OwningCharacter = Cast<AFWCharacter>(TryGetPawnOwner());
		if (!OwningCharacter) {
			return;
		}
	}

	const FVector Velocity = OwningCharacter->GetVelocity();

	// XY 평면 속도 크기
	GroundSpeed = Velocity.Size2D();

	// 이동 여부 (Idle 판정)
	bIsMoving = GroundSpeed > 3.f;

	const UCharacterMovementComponent* Move = OwningCharacter->GetCharacterMovement();
	bIsFalling = Move && Move->IsFalling();

	// 이동 방향으로 몸이 회전하는 동안에는 전진 보폭을 유지한다.
	// 급반전 시 몸과 속도의 각도 차이를 그대로 쓰면 후진과 옆걸음 모션을 차례로 거친다.
	const bool bFaceMovement = Move && Move->bOrientRotationToMovement && Move->IsMovingOnGround();
	Direction = bFaceMovement ? 0.f : UKismetAnimationLibrary::CalculateDirection(Velocity, OwningCharacter->GetActorRotation());
}


