// Anjiao · UAnjiaoInputCollectorComponent 实现（C8；MOD-INP 采集侧）。
// 读键 → 译意图 → 调一次 API-INP-001（经 Core 接口）；零 RUN-* 写、零持锁、载荷零秒数。
// 红线自检：本文件不出现 RUN-INP-ACTION-GATE 赋值（GWT-INP-08②）；不自建「是否可行动」布尔。
#include "AnjiaoInputCollectorComponent.h"
#include "AnjiaoUiService.h"
#include "Services/AnjiaoInputApi.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputActionValue.h"
#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"

UAnjiaoInputCollectorComponent::UAnjiaoInputCollectorComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // 采集侧无规则节拍（事件驱动）
}

void UAnjiaoInputCollectorComponent::BeginPlay()
{
	Super::BeginPlay();
	// IMC 上下文挂载（键位 ⛔OPEN-0248 留接缝；资产由装配根 ConfigureInput 注入）。
	if (MappingContext == nullptr)
	{
		return; // 未配置 ⇒ 不挂载（不猜键位）
	}
	if (APlayerController* PC = Cast<APlayerController>(GetOwner()))
	{
		if (ULocalPlayer* LP = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsys = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				Subsys->AddMappingContext(MappingContext, 0);
			}
		}
	}
}

void UAnjiaoInputCollectorComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (MappingContext != nullptr)
	{
		if (APlayerController* PC = Cast<APlayerController>(GetOwner()))
		{
			if (ULocalPlayer* LP = PC->GetLocalPlayer())
			{
				if (UEnhancedInputLocalPlayerSubsystem* Subsys = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
				{
					Subsys->RemoveMappingContext(MappingContext);
				}
			}
		}
	}
	Super::EndPlay(EndPlayReason);
}

void UAnjiaoInputCollectorComponent::ConfigureInput(UInputMappingContext* InContext,
	UInputAction* InAttackAction, UInputAction* InMoveAction)
{
	MappingContext = InContext;
	AttackAction = InAttackAction;
	MoveAction = InMoveAction;

	// 绑定 Enhanced Input 动作（读键 → 译意图；时长一律由门控查表，载荷零秒数）。
	if (APlayerController* PC = Cast<APlayerController>(GetOwner()))
	{
		if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PC->InputComponent))
		{
			if (AttackAction != nullptr)
			{
				EIC->BindAction(AttackAction, ETriggerEvent::Started, this, &UAnjiaoInputCollectorComponent::OnAttackTriggered);
			}
			if (MoveAction != nullptr)
			{
				EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &UAnjiaoInputCollectorComponent::OnMoveTriggered);
			}
		}
	}
}

void UAnjiaoInputCollectorComponent::OnAttackTriggered(const FInputActionValue& Value)
{
	// 译成意图（零秒数、零判定结论）：动作行 ID 由键位映射决定（⛔OPEN-0248 具体键值归内容批）。
	// 本批默认近战攻击行（结构锚点）；目标寻址由调用方填（采集侧只发起，不判射程）。
	// C12：经 EVT-UI-001 意图回模拟层（契约 41：采集侧译意图 → 发布 → MOD-INP 订阅转调 API-INP-001）。
	if (UiService != nullptr)
	{
		FAnjiaoUiActionIntent UiIntent;
		UiIntent.ActionRowId = FName(TEXT("ACT-EXEC-ATTACK-MELEE"));
		UiService->PublishActionIntent(UiIntent);
		return;
	}
	// 回退（UI 服务未注入，兼容 C8 测试）：直调门控一次。
	if (InputApi == nullptr)
	{
		return; // 门控未注入 ⇒ 无副作用（不猜）
	}
	FAnjiaoActionIntent Intent;
	Intent.ActionRowId = FName(TEXT("ACT-EXEC-ATTACK-MELEE"));
	InputApi->BeginAction(Intent); // 调一次 API-INP-001（准入唯一在门控）
}

void UAnjiaoInputCollectorComponent::OnMoveTriggered(const FInputActionValue& Value)
{
	if (InputApi == nullptr)
	{
		return;
	}
	// 移动轴 → 移动沿回报（移动权威在移动组件；本组件只通知门控站定起点重写）。
	const FVector2D Axis = Value.Get<FVector2D>();
	const bool bMoving = !Axis.IsNearlyZero();
	if (bMoving == bLastReportedMoving)
	{
		return; // 幂等沿
	}
	bLastReportedMoving = bMoving;
	FAnjiaoCellKey Cell; // 目标格键由移动权威填（本组件只回报移动事实）
	InputApi->ReportMovement(bMoving, Cell);
}