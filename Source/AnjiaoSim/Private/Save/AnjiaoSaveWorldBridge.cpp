// Anjiao · UAnjiaoSaveWorldBridge 实现（C7；IAnjiaoSaveBridge 的 Sim 侧）。
// 机械搬运面：零规则/零数值/零派生量计算（D-1/I-5）。收面只读值拷贝；回填各 writer 写自己那份（L8）。
// 发号器/随机流水逐字恢复（D-10）；读档不结算（I-8）。#13~#21 无 writer 宿主的面填声明零值/留接缝（L3）。
#include "Save/AnjiaoSaveWorldBridge.h"
#include "World/AnjiaoClockSubsystem.h"
#include "World/AnjiaoWorldIndexSubsystem.h"
#include "Character/AnjiaoPressureTickService.h"
#include "Character/AnjiaoCharacterComponent.h"
#include "Item/AnjiaoItemSubsystem.h"
#include "Combat/AnjiaoCombatSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

// ============================================================ 宿主生命周期

bool UAnjiaoSaveWorldBridge::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE || WorldType == EWorldType::Editor;
}

void UAnjiaoSaveWorldBridge::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	// 收集本世界各 writer 宿主（时钟是进程级，经 GameInstance 取）。
	if (UGameInstance* GI = World->GetGameInstance())
	{
		Clock = GI->GetSubsystem<UAnjiaoClockSubsystem>();
	}
	Pressure = World->GetSubsystem<UAnjiaoPressureTickService>();
	Item = World->GetSubsystem<UAnjiaoItemSubsystem>();
	Combat = World->GetSubsystem<UAnjiaoCombatSubsystem>();
	WorldIndex = World->GetSubsystem<UAnjiaoWorldIndexSubsystem>();
}

void UAnjiaoSaveWorldBridge::Deinitialize()
{
	Clock = nullptr;
	Pressure = nullptr;
	Item = nullptr;
	Combat = nullptr;
	WorldIndex = nullptr;
	Super::Deinitialize();
}

// ============================================================ CollectSlot（W5 收面，只读）

void UAnjiaoSaveWorldBridge::CollectSlot(FAnjiaoSaveSlot& OutSlot, bool& bOutHasWorld) const
{
	bOutHasWorld = (GetWorld() != nullptr);

	// #1 SEC-CLOCK + #2 SEC-EXPIRY（进程级时钟；跨 World 不销毁）。
	if (UAnjiaoClockSubsystem* C = Clock.Get())
	{
		OutSlot.Clock = C->GetGameClock();
		OutSlot.ExpiryQueue = C->GetExpiryQueue();
	}

	// #3 SEC-CHR-ATTR + #4 SEC-CHR-PRESSURE（角色面经压力服务取主角色）。
	if (UAnjiaoPressureTickService* P = Pressure.Get())
	{
		if (UAnjiaoCharacterComponent* Char = P->GetPrimaryCharacter())
		{
			OutSlot.CharacterAttributes = Char->GetAttributes();
			OutSlot.Pressures = Char->GetPressures();
		}
	}

	// #5 SEC-RNG + #6 SEC-VITALS + #7 SEC-MITIGATION（战斗子系统）。
	if (UAnjiaoCombatSubsystem* Cbt = Combat.Get())
	{
		OutSlot.RngStreams = Cbt->GetRngStreams();
		Cbt->CollectVitalsAndMitigations(OutSlot.Vitals, OutSlot.Mitigations);
	}

	// #8~#12 SEC-ITEM/INVENTORY/EQUIPPED/SPOILAGE/PRESET（物品子系统五面）。
	if (UAnjiaoItemSubsystem* It = Item.Get())
	{
		It->ExportState(OutSlot.ItemInstances, OutSlot.Inventory, OutSlot.Equipped, OutSlot.Spoilage, OutSlot.ItemPresets);
	}

	// #15 SEC-WORLD 的 RUN-WORLD-STATE（已探索区块，writer MOD-WRL，经世界索引）。
	if (UAnjiaoWorldIndexSubsystem* WI = WorldIndex.Get())
	{
		OutSlot.WorldState.ExploredChunks = WI->GetExploredChunks();
	}

	// #13/#14（设施/料理，C9）、#15 RUN-ECO-POPULATION（种群，C10）、#16/#17（成长/门控，C8）、
	// #18（法术/增益，C10）、#19（经济，C11 冻结）、#20/#21（唯一/地牢，C11）：
	// 本批无 writer 宿主 ⇒ 保持 FAnjiaoSaveSlot 默认声明零值（L3：不造写入方、不猜进度）。
	// header 由 MOD-SAV 另行盖章（本桥不碰 header）。
}

// ============================================================ RestoreSlot（L8/L9 回填，各 writer 写自己那份）

bool UAnjiaoSaveWorldBridge::RestoreSlot(const FAnjiaoSaveSlot& InSlot)
{
	// #1/#2：时钟与到期队列逐字恢复（读档不结算，I-8）。
	if (UAnjiaoClockSubsystem* C = Clock.Get())
	{
		C->RestoreFromSave(InSlot.Clock.SimSeconds, InSlot.ExpiryQueue);
	}

	// #3/#4：角色面回填（派生量零回填，读档后现算）。
	if (UAnjiaoPressureTickService* P = Pressure.Get())
	{
		if (UAnjiaoCharacterComponent* Char = P->GetPrimaryCharacter())
		{
			Char->RestoreFromSave(InSlot.CharacterAttributes, InSlot.Pressures);
		}
	}

	// #5/#6/#7：随机流逐字恢复 + 逐实体面回填（行 ID 悬空 ⇒ false）。
	if (UAnjiaoCombatSubsystem* Cbt = Combat.Get())
	{
		if (!Cbt->RestoreFromSave(InSlot.RngStreams, InSlot.Vitals, InSlot.Mitigations))
		{
			return false;
		}
	}

	// #8~#12：物品五面回填（发号器逐字恢复，禁重算）。
	if (UAnjiaoItemSubsystem* It = Item.Get())
	{
		FAnjiaoItemInstances Inst = InSlot.ItemInstances;
		FAnjiaoInventory Inv = InSlot.Inventory;
		FAnjiaoEquipped Eq = InSlot.Equipped;
		FAnjiaoSpoilageBindings Sp = InSlot.Spoilage;
		FAnjiaoItemPresets Pr = InSlot.ItemPresets;
		It->ImportState(MoveTemp(Inst), MoveTemp(Inv), MoveTemp(Eq), MoveTemp(Sp), MoveTemp(Pr));
	}

	// #15 RUN-WORLD-STATE：已探索区块回填（writer MOD-WRL）。
	if (UAnjiaoWorldIndexSubsystem* WI = WorldIndex.Get())
	{
		for (const FAnjiaoChunkKey& Chunk : InSlot.WorldState.ExploredChunks)
		{
			WI->MarkChunkExplored(Chunk);
		}
	}

	// #13/#14/#16~#21：本批无 writer 宿主 ⇒ 回填留接缝（C8~C11 实装时经各自子系统恢复）。
	// 这些面在档里有值（迁移补的声明零值或旧档进度），但本批不造写入方（L3）；
	// 待 owning 批次实装后，在此补对应 Restore 调用（同 #1~#12 手法）。
	return true;
}

// ============================================================ ValidateRestored（L10 不变式校验）

bool UAnjiaoSaveWorldBridge::ValidateRestored(const FAnjiaoSaveSlot& InSlot) const
{
	// 行 ID 不悬空：逐实体面的实体必须已登记（RestoreSlot 已校验，此处复核）。
	if (UAnjiaoCombatSubsystem* Cbt = Combat.Get())
	{
		for (const FAnjiaoVitalsEntry& V : InSlot.Vitals)
		{
			if (Cbt->FindDamageable(V.RowId, V.InstanceId) == nullptr)
			{
				return false;
			}
		}
	}

	// SimSeconds 与到期队列绝对时刻自洽：队列项截止 >= 0（绝对时刻，非负）；
	// CurrentHp 与三压力在域内由各 writer 的 Restore 内含断言（RestoreVitals 越界断言、压力面域校验）。
	for (const FAnjiaoExpiryEntry& Entry : InSlot.ExpiryQueue)
	{
		if (Entry.DeadlineSimSeconds < 0)
		{
			return false; // 绝对截止时刻不得为负（哨兵 −1 仅用于面内字段，队列项是真实到期时刻）
		}
	}

	// 发号器自洽：NextInstanceId 必须 > 所有已存实例号（不撞号，D-10）。
	int64 MaxInstance = 0;
	for (const FAnjiaoItemEntry& Entry : InSlot.ItemInstances.Instances)
	{
		MaxInstance = FMath::Max(MaxInstance, Entry.InstanceId);
	}
	if (InSlot.ItemInstances.NextInstanceId <= MaxInstance)
	{
		return false; // 发号器未领先最大实例号 ⇒ 读档后会撞号
	}
	return true;
}

// ============================================================ 测试夹具

#if WITH_DEV_AUTOMATION_TESTS
void UAnjiaoSaveWorldBridge::InitializeForTest(UAnjiaoClockSubsystem* InClock, UAnjiaoPressureTickService* InPressure,
	UAnjiaoItemSubsystem* InItem, UAnjiaoCombatSubsystem* InCombat, UAnjiaoWorldIndexSubsystem* InWorldIndex)
{
	Clock = InClock;
	Pressure = InPressure;
	Item = InItem;
	Combat = InCombat;
	WorldIndex = InWorldIndex;
}
#endif