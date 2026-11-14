// Anjiao · UAnjiaoMenuWidget 实现（C12；按钮→意图薄壳，布局 ⛔OPEN-0249）。
// 只发布 EVT-UI-002~008 意图（发完即结束）；零 RUN-* 写、零自算保费/死亡/难度/长休判定。
#include "AnjiaoMenuWidget.h"
#include "AnjiaoUiService.h"

void UAnjiaoMenuWidget::InitWithUiService(UAnjiaoUiService* InService)
{
	UiService = InService;
}

void UAnjiaoMenuWidget::SendDungeonIntent(EAnjiaoUiDungeonKind Kind, const TArray<int64>& InsuredEquipmentIds)
{
	if (UiService == nullptr) { return; }
	FAnjiaoUiDungeonIntent Intent;
	Intent.Kind = Kind;
	Intent.InsuredEquipmentIds = InsuredEquipmentIds;
	UiService->PublishDungeonIntent(Intent);
}

void UAnjiaoMenuWidget::SendDeathChoiceIntent(EAnjiaoDeathChoice Choice)
{
	if (UiService == nullptr) { return; }
	FAnjiaoUiDeathIntent Intent;
	Intent.Choice = Choice;
	UiService->PublishDeathChoiceIntent(Intent);
}

void UAnjiaoMenuWidget::SendSaveManualIntent(const FString& DisplayName)
{
	if (UiService == nullptr) { return; }
	FAnjiaoUiSaveIntent Intent;
	Intent.Kind = EAnjiaoUiSaveKind::SAVE_MANUAL;
	Intent.DisplayName = DisplayName;
	UiService->PublishSaveIntent(Intent);
}

void UAnjiaoMenuWidget::SendLoadSlotIntent(int32 SlotId)
{
	if (UiService == nullptr) { return; }
	FAnjiaoUiSaveIntent Intent;
	Intent.Kind = EAnjiaoUiSaveKind::LOAD_SLOT;
	Intent.SlotId = SlotId;
	UiService->PublishSaveIntent(Intent);
}

void UAnjiaoMenuWidget::SendSwapIntent(EAnjiaoSlot EquipSlot, int64 InstanceId, bool bUnequip)
{
	if (UiService == nullptr) { return; }
	FAnjiaoUiSwapIntent Intent;
	Intent.Slot = EquipSlot;
	Intent.InstanceId = InstanceId;
	Intent.bUnequip = bUnequip;
	UiService->PublishSwapIntent(Intent);
}

void UAnjiaoMenuWidget::SendCreateIntent(const FAnjiaoUiCreateIntent& Intent)
{
	if (UiService == nullptr) { return; }
	UiService->PublishCreateIntent(Intent);
}

void UAnjiaoMenuWidget::SendRestIntent(EAnjiaoRestKind RestKind, bool bSpendHitDie)
{
	if (UiService == nullptr) { return; }
	FAnjiaoUiRestIntent Intent;
	Intent.RestKind = RestKind;
	Intent.bSpendHitDie = bSpendHitDie;
	UiService->PublishRestIntent(Intent);
}

void UAnjiaoMenuWidget::SendAllocatePointIntent(EAnjiaoAbility Attr, int32 NewScore)
{
	if (UiService == nullptr) { return; }
	FAnjiaoUiAllocateIntent Intent;
	Intent.Attr = Attr;
	Intent.NewScore = NewScore;
	UiService->PublishAllocatePointIntent(Intent);
}
