// Anjiao · UAnjiaoHudWidget 实现（C12；HUD 主控件薄壳，布局 ⛔OPEN-0249）。
// 只绑 UiService 只读快照 + 订阅刷新通知；零 RUN-* 写、零自算读数（GWT-UI-03）。
#include "AnjiaoHudWidget.h"
#include "AnjiaoUiService.h"

void UAnjiaoHudWidget::InitWithUiService(UAnjiaoUiService* InService)
{
	UiService = InService;
}

FAnjiaoUiHudReadout UAnjiaoHudWidget::GetHudReadout() const
{
	return UiService ? UiService->GetHudReadout() : FAnjiaoUiHudReadout();
}

const TArray<FAnjiaoDamageResolved>& UAnjiaoHudWidget::GetRecentDamageEvents() const
{
	static const TArray<FAnjiaoDamageResolved> Empty;
	return UiService ? UiService->GetRecentDamageEvents() : Empty;
}

void UAnjiaoHudWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (UiService != nullptr)
	{
		RefreshHandle = UiService->OnHudRefresh().AddUObject(this, &UAnjiaoHudWidget::HandleHudRefresh);
	}
}

void UAnjiaoHudWidget::NativeDestruct()
{
	if (UiService != nullptr && RefreshHandle.IsValid())
	{
		UiService->OnHudRefresh().Remove(RefreshHandle);
		RefreshHandle.Reset();
	}
	Super::NativeDestruct();
}

void UAnjiaoHudWidget::HandleHudRefresh()
{
	// 事件驱动刷新（蓝图实现具体渲染；布局 ⛔OPEN-0249，本批只交通路）。
	OnHudRefreshed();
}
