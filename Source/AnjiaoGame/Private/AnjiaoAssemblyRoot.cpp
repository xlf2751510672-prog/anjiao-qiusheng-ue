// Anjiao · the single assembly root (C1, ARC-TOPOLOGY D-7).
// 全工程 API-* 实现指针的唯一赋值点（Scripts/topo_check.py 强制）。只做注入，零业务规则（B-4）。
#include "AnjiaoAssemblyRoot.h"
#include "Services/AnjiaoServiceRegistry.h"
#include "Data/AnjiaoContentSubsystem.h"
#include "World/AnjiaoClockSubsystem.h"
#include "World/AnjiaoWorldIndexSubsystem.h"
#include "Character/AnjiaoPressureTickService.h"
#include "Combat/AnjiaoCombatSubsystem.h"
#include "Combat/AnjiaoDiceService.h"
#include "Item/AnjiaoItemSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

void AnjiaoAssemblyRoot::AssembleProcess(UGameInstance* GameInstance)
{
	// ============================================================================
	// 进程域绑定表（D-7 唯一点）。归属批次实装时在此补一行，
	// 不得在别处绑定、不得造 stub 实现、不得猜值（L3 / ADR-S-0026 D-3）。
	// 宿主 = GameInstance 级 Subsystem（ARC-OWNERSHIP D-1/D-2 白名单三件 + MOD-SAV）。
	//
	// ✅ C2（数据管线）已兑现：内容表/资产绑定只读快照访问口（ARC-DATAPIPELINE / ADR-S-0012）。
	//    绑定 id = "ContentSnapshot"（非编号 API-*，不预占号段 L10）；实现体在 AnjiaoSim，
	//    由 GameInstance SubsystemCollection 持有（注册表只弱观察，GC 规则 D-3）。
	// ✅ C3（MOD-WRL）已兑现：时钟/日历（API-WRL-001~008，IAnjiaoClockApi）。
	//    绑定 id = "WorldClock"；宿主进程级（ARC-OWNERSHIP D-2 白名单第①件，跨 World 不销毁）。
	//    LoadCalendar 在 SEQ-BOOT 世界生成之前（模块卡 §3）；缺行启动断言报 OPEN 号（GWT-WRL-07）。
	// ⛔ 接缝 C7（MOD-SAV）：存档会话 Subsystem               → ANJIAO_BIND_API_PROCESS(...)
	// ============================================================================
	checkf(GameInstance, TEXT("[Anjiao] AssembleProcess: GameInstance host is null (D-7)."));

	UAnjiaoContentSubsystem* Content = GameInstance->GetSubsystem<UAnjiaoContentSubsystem>();
	checkf(Content, TEXT("[Anjiao] AssembleProcess: UAnjiaoContentSubsystem missing — host whitelist broken (D-2)."));
	Content->LoadContent(); // SEQ-BOOT：启动期一次成型，二次装载即断言（ADR-S-0012 I-2）。
	ANJIAO_BIND_API_PROCESS(FName(TEXT("ContentSnapshot")), Content);

	UAnjiaoClockSubsystem* Clock = GameInstance->GetSubsystem<UAnjiaoClockSubsystem>();
	checkf(Clock, TEXT("[Anjiao] AssembleProcess: UAnjiaoClockSubsystem missing — host whitelist broken (D-2)."));
	Clock->LoadCalendar(); // SEQ-BOOT：日历一次成型；先于世界生成（否则首日结算丢失）。
	ANJIAO_BIND_API_PROCESS(FName(TEXT("WorldClock")), Clock);

	UE_LOG(LogTemp, Log,
		TEXT("[Anjiao] Assembly root (process): 2 API services bound (ContentSnapshot C2, WorldClock C3); C7 seam remains at this single site (D-7)."));
}

void AnjiaoAssemblyRoot::DisassembleProcess()
{
	FAnjiaoServiceRegistry::Get().UnbindAllProcess();
	UE_LOG(LogTemp, Log, TEXT("[Anjiao] Assembly root (process): unbound all (GameInstance shutdown)."));
}

void AnjiaoAssemblyRoot::AssembleWorld(UWorld* World)
{
	// ============================================================================
	// World 域绑定表（D-7 唯一点）。归属批次实装时在此补一行。
	// 宿主 = World 级 Subsystem / 服务（ARC-OWNERSHIP D-1）。
	//
	// ✅ C3（MOD-WRL）已兑现：空间索引（API-WRL-009~011，IAnjiaoWorldIndexApi）。
	//    绑定 id = "WorldIndex"；宿主 World 级（探索进度按 World 分仓，主世界不因进地牢丢失）。
	// ✅ C4（MOD-CHR）已兑现：属性/三压力节拍服务（CG-ATTR，JOB-PRESSURE-TICK）。
	//    绑定 id = "CharacterPressure"（非编号 API-*，不预占号段 L10）；宿主 World 级 UWorldSubsystem。
	//    LoadPressureConfig 在 SEQ-BOOT 显式调用（同 C3 LoadCalendar）；缺行启动断言报 OPEN-0223（GWT-ATTR-08）。
	//    每角色 IAnjiaoCharacterApi 由 UAnjiaoCharacterComponent 实现，B15 创建链生成时经 RegisterCharacter 登记。
	// ✅ C5（MOD-CHT）已兑现：骰子唯一入口（非 UObject，ARC-RNG）+ 战斗服务（API-CHT-006 / 可伤组件登记）。
	//    绑定 id = "CombatDice"（共享指针，宿主 UAnjiaoCombatSubsystem 持 TSharedRef）+ "CombatService"。
	//    LoadCombatConfig 在 SEQ-BOOT 显式调用（同 C3/C4）；缺 CRIT-* 行启动断言报 OPEN-0008（GWT-CHT-07）。
	//    叠加统一服务 API-CHT-003 是静态纯函数（AnjiaoStackRules），不经注册表（编译期供给，同 API-WRL-012）。
	// ✅ C6（MOD-ITEM）已兑现：容器/堆叠/重量轨/耐久两层 + 实例发号器（API-ITEM-001~020）。
	//    绑定 id = "ItemService"；宿主 World 级 UWorldSubsystem（物品宿主是容器不是持物者，D-7）。
	//    LoadItemConfig 在 SEQ-BOOT 显式调用（同 C3/C4/C5）；四组空列接缝被请求时断言报号（GWT-ITEM-07）。
	//    角色登记（RegisterCharacter）归创建链 B15；C6 测试夹具直注。上游接缝：API-CHR-005/001/004 + 时钟。
	// ⛔ 接缝 C8（MOD-INP/MOD-CLS）：门控与成长 → ANJIAO_BIND_API_WORLD(...)
	// ⛔ 接缝 C9（MOD-BLD/MOD-FOOD）：设施调度/食谱腐坏 → ANJIAO_BIND_API_WORLD(...)
	// ⛔ 接缝 C10（MOD-ECO/MOD-MGC）：生态结算/法术增益位 → ANJIAO_BIND_API_WORLD(...)
	// ⛔ 接缝 C11（MOD-ECON/MOD-DUN）：定价交易/地牢撤离（冻结项零代码）→ ANJIAO_BIND_API_WORLD(...)
	// ============================================================================
	checkf(World, TEXT("[Anjiao] AssembleWorld: World host is null (D-7)."));

	UAnjiaoWorldIndexSubsystem* WorldIndex = World->GetSubsystem<UAnjiaoWorldIndexSubsystem>();
	checkf(WorldIndex, TEXT("[Anjiao] AssembleWorld: UAnjiaoWorldIndexSubsystem missing — host whitelist broken (D-1)."));
	ANJIAO_BIND_API_WORLD(FName(TEXT("WorldIndex")), WorldIndex);

	UAnjiaoPressureTickService* Pressure = World->GetSubsystem<UAnjiaoPressureTickService>();
	checkf(Pressure, TEXT("[Anjiao] AssembleWorld: UAnjiaoPressureTickService missing — host whitelist broken (D-1)."));
	Pressure->LoadPressureConfig(); // SEQ-BOOT：压力配置一次成型 + 向时钟登记 JOB-PRESSURE-TICK provider。
	ANJIAO_BIND_API_WORLD(FName(TEXT("CharacterPressure")), Pressure);

	UAnjiaoCombatSubsystem* Combat = World->GetSubsystem<UAnjiaoCombatSubsystem>();
	checkf(Combat, TEXT("[Anjiao] AssembleWorld: UAnjiaoCombatSubsystem missing — host whitelist broken (D-1)."));
	Combat->LoadCombatConfig(); // SEQ-BOOT：战斗配置一次成型；缺 CRIT-* 行启动断言报 OPEN-0008（GWT-CHT-07）。
	ANJIAO_BIND_API_WORLD(FName(TEXT("CombatDice")), Combat->GetDiceService()); // 非 UObject 共享指针（ARC-RNG 1.1）
	ANJIAO_BIND_API_WORLD(FName(TEXT("CombatService")), Combat);

	UAnjiaoItemSubsystem* Item = World->GetSubsystem<UAnjiaoItemSubsystem>();
	checkf(Item, TEXT("[Anjiao] AssembleWorld: UAnjiaoItemSubsystem missing — host whitelist broken (D-1)."));
	// 时钟/内容是进程级宿主（AssembleProcess 已绑）；经 GameInstance 取，不依赖 AssembleProcess 局部变量。
	UGameInstance* GI = World->GetGameInstance();
	checkf(GI, TEXT("[Anjiao] AssembleWorld: GameInstance missing — process scope not assembled (D-2)."));
	if (GI != nullptr)
	{
		Item->SetClock(GI->GetSubsystem<UAnjiaoClockSubsystem>()); // 到期队列投递/撤销 + DeadlineOf（C3）。
		Item->SetContentApi(GI->GetSubsystem<UAnjiaoContentSubsystem>()); // 内容快照只读口（C2）。
	}
	Item->LoadItemConfig(); // SEQ-BOOT：物品配置一次成型；四组空列接缝被请求时断言报号（GWT-ITEM-07）。
	ANJIAO_BIND_API_WORLD(FName(TEXT("ItemService")), Item);

	UE_LOG(LogTemp, Log,
		TEXT("[Anjiao] Assembly root (world '%s'): 5 API services bound (WorldIndex C3, CharacterPressure C4, CombatDice+CombatService C5, ItemService C6); C8~C11 seams remain at this single site (D-7)."),
		*GetNameSafe(World));
}

void AnjiaoAssemblyRoot::DisassembleWorld()
{
	FAnjiaoServiceRegistry::Get().UnbindAllWorld();
	UE_LOG(LogTemp, Log, TEXT("[Anjiao] Assembly root (world): unbound all (GameMode EndPlay)."));
}