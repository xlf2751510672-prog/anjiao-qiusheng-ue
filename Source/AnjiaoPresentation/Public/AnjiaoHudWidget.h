// Anjiao · UAnjiaoHudWidget — HUD 主控件（C12；模块卡 32 §4 第一行，UMG 原生不用 CommonUI）。
// 表现层控件（随玩家 Pawn 视口，装配根挂视口）：零 RUN-*（只持控件绑定与刷新缓存）。
// 纪律：只绑 UAnjiaoUiService 只读快照渲染四项可读 + 地牢面板；不自算任何读数（GWT-UI-03/04）。
// U 组接缝：HUD 布局/信息层级/界面清单 ⛔OPEN-0249 —— 本批只交控件壳与绑定通路，不建具体布局（L3）。
// 刷新由事件驱动（订阅 UiService OnHudRefresh）；逐帧插值属呈现侧动画，不读规则、不写 RUN-*（模块卡 §6）。
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Services/AnjiaoUiApi.h"
#include "AnjiaoHudWidget.generated.h"

class UAnjiaoUiService;

UCLASS()
class ANJIAOPRESENTATION_API UAnjiaoHudWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** 装配根注入 UI 服务（只读消费面 + 刷新通知）。 */
	void InitWithUiService(UAnjiaoUiService* InService);

	/** 当前只读快照（控件绑定用；全数转抄权威读数，零自算）。 */
	UFUNCTION(BlueprintPure, Category = "Anjiao|UI")
	FAnjiaoUiHudReadout GetHudReadout() const;

	/** 伤害飘字事件流（EVT-CHT-001 转抄；只读）。 */
	UFUNCTION(BlueprintPure, Category = "Anjiao|UI")
	const TArray<FAnjiaoDamageResolved>& GetRecentDamageEvents() const;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	/** 刷新回调（事件驱动；蓝图可实现具体渲染，布局 ⛔OPEN-0249）。 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Anjiao|UI")
	void OnHudRefreshed();

private:
	void HandleHudRefresh();

	UPROPERTY(Transient)
	TObjectPtr<UAnjiaoUiService> UiService;

	FDelegateHandle RefreshHandle;
};
