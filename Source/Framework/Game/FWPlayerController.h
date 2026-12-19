// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FWPlayerController.generated.h"

class AFWCameraRig;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class UFWStatusBarWidget;
class UFWChatWidget;
class UFWNetworkSubsystem;
class AFWCharacter;
class AFWSkillIndicator;
class UFWMiniMapWidget;

enum class EFWChatChannel : uint8;

/** 스킬 범위 표시를 띄우고 발동하는 방식 **/
UENUM(BlueprintType)
enum class EFWSkillCastMode : uint8
{
	/** 스킬 키를 누르면 범위 표시, 마우스 좌클릭시 발동, 키를 떼면 발동 하지 않고 표시만 끔**/
	HoldAndClick,

	/** 스킬 키를 누르면 범위 표시, 좌클릭으로 발동 / 우클릭으로 취소 **/
	PressAndClick
};

/** 스킬 하나의 범위 표시 설정 **/
USTRUCT(BlueprintType)
struct FFWSkillAimSpec
{
	GENERATED_BODY()

	/** false면 범위 표시 없이 키를 누르는 즉시 발동 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	bool bShowIndicator = true;

	/** 스킬이 나아가는 거리 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	float Range = 1000.f;

	/** 스킬 폭 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	float Width = 120.f;

	/** 스킬 쿨타임 : 스킬이 사용된 순간부터 시작 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill", meta = (ClampMin = "0.0"))
	float Cooldown = 0.5f;

	/** 스킬을 맞은 대상에게 주는 데미지 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill", meta = (ClampMin = "0"))
	int32 Damage = 10;
};

/** 스킬 하나의 사용 상태(쿨타임, 서버 응답 대기, 발동을 확정한 순간의 범위와 판정 결과) **/
struct FFWSkillUseState
{
	double CooldownEndTime = 0.0;	// 이 시간이 지나야 재사용 가능
	bool bWaitingServer = false;	// 요청을 보내고 서버 응답 기다리기
	FVector Origin = FVector::ZeroVector;	// 확정 순간의 시작점 (그린 값)
	FVector Direction = FVector::ForwardVector;	// 확정 순간의 방향 (그린 값)
	TArray<int32> HitPlayerIds;	// 확정 순간 범위에 피격된 다른 플레이어
};

UCLASS()
class FRAMEWORK_API AFWPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AFWPlayerController();

	/** MiniMap 클릭 등 외부에서 특정 월드 지점으로 이동 요청 **/
	UFUNCTION(BlueprintCallable, Category = "Movement")
	void MoveToWorldLocation(const FVector& WorldLocation);

	/** 내 캐릭터 → 목적지 경로 (도착하면 빈 배열). 미니맵 Slate/HUD 방식이 공통으로 사용 **/
	const TArray<FVector>& GetMovePathPoints() const { return CurrentMovePathPoints; }

	/** HUD 방식이 미니맵 위젯의 위치·설정을 읽을 때 사용 **/
	UFWMiniMapWidget* GetMiniMapWidget() const { return MiniMapWidgetInstance; }

	/** 포커스를 잃어 눌려 있던 키가 강제로 풀릴 때 호출됨. 조준 중이던 스킬은 발동하지 않고 취소 **/
	virtual void FlushPressedKeys() override;

	/** Called by AFWBushVolume when the local pawn enters/leaves a bush. */
	void OnLocalPawnBushOverlap(int32 BushId, bool bEntered);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<class UFWMiniMapWidget> MiniMapWidgetClass;

	/** StatusBar 위젯 클래스 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UFWStatusBarWidget> StatusBarWidgetClass;

	/** chat 위젯 클래스 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UFWChatWidget> ChatWidgetClass;

	/** 채팅 입력 중 우클릭 이동 허용, false면 입력 중에는 이동 차단 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chat")
	bool bAllowMouseMoveWhileChatting = true;
	
private:
	UPROPERTY()
	TObjectPtr<class UFWMiniMapWidget> MiniMapWidgetInstance;

	UPROPERTY()
	TObjectPtr<UFWStatusBarWidget> StatusBarWidgetInstance;

	UPROPERTY()
	TObjectPtr<UFWChatWidget> ChatWidgetInstance;

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;
	virtual void PlayerTick(float DeltaTime) override;

	// ---- Enhanced Input ----
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;      // 우클릭 이동

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SkillQAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SkillWAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SkillEAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SkillRAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ZoomAction;      // 마우스 휠

	// ---- Camera Rig ----
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> RecenterCameraAction; // 스페이스바

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> CameraLockToggleAction; // 카메라 고정 토글 Y

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> OpenChatAction;   // Enter (Shift+Enter = 전체)

	// ---- 이동 파라미터 ----
	/** 목적지에 이 거리 안으로 들어오면 도착으로 간주하고 멈춤(작을수록 정확) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float DestinationAcceptanceRadius = 10.f;

	/** 커서 지점 판별에 쓸 트레이스 채널 (기본: Visibility) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	
	// Editor에서 CollisionChannel Default를 Visibility로 설정하면, Editor에서 지정한 CollisionProfile에 따라 Trace가 동작한다.
	// Floor처리 할 때는 Visibility로 설정하고, Floor에 CollisionProfile을 Block으로 설정
	TEnumAsByte<ECollisionChannel> MoveTraceChannel = ECC_GameTraceChannel1;

	// ---- 클릭 위치 마커 ----
	/** 이동 목표 지점에 마커를 그릴지 여부 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Marker")
	bool bShowMoveMarker = true;

	/** 마커 링 반지름 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Marker")
	float MarkerRadius = 40.f;

	/** 마커 색상 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Marker")
	FColor MarkerColor = FColor::Green;

	/** 이동 경로 표시 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Marker")
	bool bShowMovePath = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Marker")
	FColor PathColor = FColor::Yellow;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Marker")
	float PathThickness = 4.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Marker")
	float PathZOffset = 5.f;	// 마커가 땅에 묻히지 않도록 Z오프셋 올리기

	// 카메라 리그 & 엣지 팬 튜닝 //
	/** 스폰할 카메라 리그 클래스 (미지정 시 AFWCameraRig 기본 사용) **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	TSubclassOf<AFWCameraRig> CameraRigClass;

	/** 스크린 엣지에서 팬 시작 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float EdgePanThreshold = 20.f;

	/** true = 리그가 캐릭터를 매 프레임 따라감 false = 자유 팬(엣지 이동) **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	bool bCameraLockedToPawn = true;

	// ---- 스킬 조준 (범위 표시) ----
	/** 범위 표시를 띄우고 발동하는 방식 **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	EFWSkillCastMode SkillCastMode = EFWSkillCastMode::HoldAndClick;

	/** 스킬별 범위 표시 설정 (0~3 = Q/W/E/R) **/
	UPROPERTY(EditAnywhere, Category = "Skill")
	FFWSkillAimSpec SkillAimSpecs[4];

	/** 스폰할 범위 표시 액터 클래스 (미지정 시 AFWSkillIndicator 기본 사용) **/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	TSubclassOf<AFWSkillIndicator> SkillIndicatorClass;

	// ---- 입력 콜백 ----
	void OnMoveTriggered(const FInputActionValue& Value);
	void OnZoom(const FInputActionValue& Value);
	void OnSkillQ(const FInputActionValue& Value);
	void OnSkillW(const FInputActionValue& Value);
	void OnSkillE(const FInputActionValue& Value);
	void OnSkillR(const FInputActionValue& Value);
	void OnSkillPressed(const FInputActionValue& Value, int32 SkillIndex);    // 스킬 키 누름 -> 범위 표시 시작
	void OnSkillReleased(const FInputActionValue& Value, int32 SkillIndex);   // 스킬 키 뗌 -> (누르고 떼기 방식) 발동
	void OnRecenterCamera(const FInputActionValue& Value);	// 리센터 스페이스바 (기존 Started)
	void OnRecenterCameraReleased(const FInputActionValue& Value); // 리센터 스페이스바 (holded)
	void OnCameraLockToggle(const FInputActionValue& Value);    // 카메라 고정 토글

	void OnOpenChat(const FInputActionValue& Value);   // Enter

	UFUNCTION()
	void HandleChatMessageSubmitted(EFWChatChannel Channel, const FString& MessageText);

	UFUNCTION()
	void HandleChatClosed();

	virtual void ActivateSkill(int32 SkillIndex);

	/** 마지막 조준 결과 (발밑 시작점, 수평 방향). 스킬이 나아갈 방향이 필요할 때 사용 **/
	const FVector& GetSkillAimOrigin() const { return SkillAimOrigin; }
	const FVector& GetSkillAimDirection() const { return SkillAimDirection; }

	/** 직선 스킬 판정 : 발밑에서 시작하여 지정된 방향으로 길이(Length), 폭(Width)인 직사각형에 피격여부 판단 및 높이 무시 **/
	bool IsInSkillLine(const FVector& Origin, const FVector& Direction, float Length, float Width, const AActor* Target) const;

	// ---- 네트워크 ----
	UPROPERTY(EditAnywhere, Category = "Network")
	FString ServerIP = TEXT("127.0.0.1");

	UPROPERTY(EditAnywhere, Category = "Network")
	int32 ServerPort = 3500;

	UPROPERTY(EditAnywhere, Category = "Network")
	FString PlayerUsername = TEXT("Player");

	/** 이동 패킷 최소 전송 간격(초). 우클릭을 누른 채 끌면 매 프레임 목적지가 바뀌므로, 이 간격으로 묶어서 가장 최근 목적지만 보낸다. */
	UPROPERTY(EditAnywhere, Category = "Network")
	float MoveSendInterval = 0.1f;

	/** 마지막으로 보낸 목적지와 이 거리(cm)보다 가까우면 다시 보내지 않는다. */
	UPROPERTY(EditAnywhere, Category = "Network")
	float MinMoveSendDistance = 10.f;

	UFUNCTION()
	void HandleLoginResult(bool bSuccess, const FString& Message);

	UFUNCTION()
	void HandleAvatarInfo(int32 PlayerId, FVector Location);

	UFUNCTION()
	void HandlePlayerAdded(int32 PlayerId, const FString& Username, FVector Location);

	UFUNCTION()
	void HandlePlayerRemoved(int32 PlayerId);

	UFUNCTION()
	void HandlePlayerMoved(int32 PlayerId, FVector Destination);

	UFUNCTION()
	void HandlePlayerHit(int32 AttackerId, int32 TargetId, int32 Damage);

	UFUNCTION()
	void HandlePlayerSkill(int32 PlayerId, int32 SkillIndex, float DirX, float DirY);

	UFUNCTION()
	void HandleSkillFailed(int32 SkillIndex);

	UFUNCTION()
	void HandleManaUpdate(float CurrentMana, float MaxMana);

	UFUNCTION()
	void HandleChatReceived(int32 SenderId, int32 Channel, const FString& SenderName, const FString& Message, bool bIsTeammate);

	UFUNCTION()
	void HandlePlayerVisibility(int32 PlayerId, bool bVisible, FVector Location);

	UFUNCTION()
	void HandleConnectionFailed(const FString& Reason);

private:
	/** 커서 아래 지점으로 이동 목표를 갱신 */
	void UpdateDestinationFromCursor();

	/** 이동 목표 지점을 설정하고(커서 우클릭, 미니맵 클릭 공용) 서버 전송을 예약 */
	void SetMoveDestination(const FVector& Destination);

	/**
	 * 예약된 목적지를 전송 제한(MoveSendInterval / MinMoveSendDistance)에 맞춰 서버로 보냄.
	 * 간격이 아직 안 지났으면 예약을 유지하고 다음 PlayerTick에서 다시 시도하므로,
	 * 우클릭을 뗀 순간의 마지막 목적지도 빠짐없이 전송된다.
	 */
	void FlushPendingMoveSend();

	FVector LastSentDestination = FVector::ZeroVector;
	double LastMoveSendTime = 0.0;
	bool bHasSentMove = false;
	bool bMoveSendPending = false;

	UFWNetworkSubsystem* GetNetwork() const;

	/** Sends the login (with our pawn's spawn point) once the connection has started and we have a pawn. */
	void TrySendLogin();
	bool bServerConnectStarted = false;
	bool bLoginSent = false;

	/** 플레이어 ID로 시작 위치 설정 **/
	bool FindStartLocationForPlayer(int32 PlayerId, FVector& OutLocation) const;

	/** 그 XY 아래 바닥을 찾아 원격 아바타 캡슐이 서는 위치를 돌려줌. 바닥이 없으면 false **/
	bool FindAvatarFloorLocation(const FVector& Location, FVector& OutLocation) const;

	/** 원격 아바타를 그 XY 의 바닥 위로 순간이동 (걷지 않음) **/
	void TeleportRemoteAvatar(AFWCharacter* Avatar, const FVector& Location);

	/** 원격 플레이어의 첫 이동이 그 플레이어 ID 의 시작 위치(Tag)면 순간이동하고 true **/
	bool TryTeleportToSpawnStart(int32 PlayerId, AFWCharacter* Avatar, const FVector& Destination);

	/**
	 * Server connected: sends the skill request toward the cursor; mana is checked/spent on the server and the skill fires in HandlePlayerSkill.
	 * No server: applies the same mana rule locally and fires immediately.
	 */
	void RequestSkill(int32 SkillIndex);

	/** ----스킬 사용 (쿨타임, 마나, 판정)---- **/
	// 현재 사용 스킬 사용 가능 여부 판단(bool 변수로 못쓰는 이유 출력)
	bool CanUseSkill(int32 SkillIndex, bool bNotify) const;

	// 스킬 사용 확정
	void UseSkill(int32 SkillIndex);

	// 스킬 판정
	void FindSkillTargets(int32 SkillIndex, const FVector& Origin, const FVector& Direction, TArray<int32>& OutPlayerIds) const;

	// 스킬별 사용 상태
	FFWSkillUseState SkillUseStates[4];

	/** 현재 목표를 향해 캐릭터를 이동시킴 (PlayerTick 에서 호출) */
	void MoveTowardDestination();

	/** 이동 목표 지점에 마커를 그림 (PlayerTick 에서 호출) */
	void DrawMoveMarker();

	/** 엣지 팬 카메라 업데이트 **/
	void UpdateEdgePanCamera(float DeltaTime);

	FVector CachedDestination = FVector::ZeroVector;
	bool bHasMoveDestination = false;

	// 리센터 홀드 중 체크
	bool bRecenterHeld = false;

	/** 현재 위치 → CachedDestination NavMesh 경로 계산 (PlayerTick 에서 DrawMovePath 전에 호출) **/
	void UpdateMovePath();

	/** UpdateMovePath 결과. [0] = 캐릭터 현재 위치, 마지막 = 목적지 **/
	TArray<FVector> CurrentMovePathPoints;

	void DrawMovePath();

	/** 채팅 입력창이 열려 있는지 — 게임 키 가드용 **/
	bool IsChatInputActive() const;

	/** 항상 GameAndUI 유지. bFocusGameViewport = true면 키보드 포커스를 게임 뷰포트로 **/
	void ApplyGameAndUIInputMode(bool bFocusGameViewport);

	/** 채팅이 닫힌 다음 틱에 게임 뷰포트 포커스 복구 **/
	void RestoreGameViewportFocus();

	// ---- 스킬 조준 (범위 표시) ----
	/** 조준 시작: 범위 표시를 띄움 (표시를 쓰지 않는 스킬은 즉시 발동) **/
	void BeginSkillAim(int32 SkillIndex);

	/** 조준 확정: 범위 표시를 끄고 스킬 발동 **/
	void CommitSkillAim();

	/** 조준 종료: 범위 표시만 끔 (취소) **/
	void EndSkillAim();

	/** 조준 중 범위 표시 갱신 (PlayerTick 에서 호출) **/
	void UpdateSkillAim();

	/** 캐릭터 발밑 -> 커서가 가리키는 지면 방향으로 조준 시작점, 방향 갱신. 캐릭터가 없으면 false **/
	bool UpdateSkillAimFromCursor();

	/** 기존 스킬 콜백(OnSkillQ~R)을 발동 함수로 호출 **/
	void FireSkill(int32 SkillIndex);

	bool IsAimingSkill() const { return AimingSkillIndex != INDEX_NONE; }

	/** 조준 중인 스킬 (0~3 = Q/W/E/R, INDEX_NONE = 조준 중 아님) **/
	int32 AimingSkillIndex = INDEX_NONE;

	FVector SkillAimOrigin = FVector::ZeroVector;
	FVector SkillAimDirection = FVector::ForwardVector;

	/** 컨트롤러가 소유하는 스킬 범위 표시 액터 **/
	UPROPERTY()
	TObjectPtr<AFWSkillIndicator> SkillIndicator;

	/** 컨트롤러가 소유하는 카메라 리그 **/
	UPROPERTY()
	TObjectPtr<AFWCameraRig> CameraRig;

	/** 서버가 부여한 내 플레이어 ID. 다른 플레이어의 add/move 이벤트와 구분하는 데 사용. */
	int32 LocalPlayerId = INDEX_NONE;

	/** 다른 플레이어를 나타내는, 이 클라이언트가 직접 스폰한 아바타들. */
	TMap<int32, TWeakObjectPtr<AFWCharacter>> RemoteAvatars;

	/** 첫 이동(로그인 직후 시작 위치 맞추기)을 이미 받은 원격 플레이어 ID **/
	TSet<int32> SpawnSyncedPlayerIds;

	/** Bushes the local pawn currently overlaps (where two bushes overlap, the last one entered counts). */
	TArray<int32> OverlappingBushIds;

	/** Last bush id sent to the server (0 = not in a bush). */
	int32 ReportedBushId = 0;
};
