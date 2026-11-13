// Anjiao · the single assembly root (C1, ARC-TOPOLOGY D-7).
// 全工程 API-* 实现指针的唯一赋值点（Scripts/topo_check.py 强制）。只做注入，零业务规则（B-4）。
#include "AnjiaoAssemblyRoot.h"
#include "Services/AnjiaoServiceRegistry.h"
#include "Data/AnjiaoContentSubsystem.h"
#include "Engine/GameInstance.h"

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
	// ⛔ 接缝 C3（MOD-WRL）：时钟/日历 GameInstance Subsystem → ANJIAO_BIND_API_PROCESS(...)
	// ⛔ 接缝 C7（MOD-SAV）：存档会话 Subsystem               → ANJIAO_BIND_API_PROCESS(...)
	// ============================================================================
	checkf(GameInstance, TEXT("[Anjiao] AssembleProcess: GameInstance host is null (D-7)."));

	UAnjiaoContentSubsystem* Content = GameInstance->GetSubsystem<UAnjiaoContentSubsystem>();
	checkf(Content, TEXT("[Anjiao] AssembleProcess: UAnjiaoContentSubsystem missing — host whitelist broken (D-2)."));
	Content->LoadContent(); // SEQ-BOOT：启动期一次成型，二次装载即断言（ADR-S-0012 I-2）。
	ANJIAO_BIND_API_PROCESS(FName(TEXT("ContentSnapshot")), Content);

	UE_LOG(LogTemp, Log,
		TEXT("[Anjiao] Assembly root (process): 1 API service bound (ContentSnapshot, C2); C3/C7 seams remain at this single site (D-7)."));
}

void AnjiaoAssemblyRoot::DisassembleProcess()
{
	FAnjiaoServiceRegistry::Get().UnbindAllProcess();
	UE_LOG(LogTemp, Log, TEXT("[Anjiao] Assembly root (process): unbound all (GameInstance shutdown)."));
}

void AnjiaoAssemblyRoot::AssembleWorld(UWorld* World)
{
	// ============================================================================
	// World 域绑定表（D-7 唯一点）。C1 = 空表：接缝留空，归属批次实装时在此补一行。
	// 宿主 = World 级 Subsystem / 服务（ARC-OWNERSHIP D-1）。
	//
	// ⛔ 接缝 C4（MOD-CHR）：属性/三压力服务   → ANJIAO_BIND_API_WORLD(...)
	// ⛔ 接缝 C5（MOD-CHT）：骰子唯一入口（非 UObject，ARC-RNG）→ ANJIAO_BIND_API_WORLD(..., MakeShared<...>())
	//                        伤害管线 / 叠加统一服务（API-CHT-003 唯一合算点）
	// ⛔ 接缝 C6（MOD-ITEM）：容器/发号器服务 → ANJIAO_BIND_API_WORLD(...)
	// ⛔ 接缝 C8（MOD-INP/MOD-CLS）：门控与成长 → ANJIAO_BIND_API_WORLD(...)
	// ⛔ 接缝 C9（MOD-BLD/MOD-FOOD）：设施调度/食谱腐坏 → ANJIAO_BIND_API_WORLD(...)
	// ⛔ 接缝 C10（MOD-ECO/MOD-MGC）：生态结算/法术增益位 → ANJIAO_BIND_API_WORLD(...)
	// ⛔ 接缝 C11（MOD-ECON/MOD-DUN）：定价交易/地牢撤离（冻结项零代码）→ ANJIAO_BIND_API_WORLD(...)
	// ============================================================================
	UE_LOG(LogTemp, Log,
		TEXT("[Anjiao] Assembly root (world '%s'): 0 API services bound — C1 seams empty; C4~C11 fill this single site (D-7)."),
		*GetNameSafe(World));
}

void AnjiaoAssemblyRoot::DisassembleWorld()
{
	FAnjiaoServiceRegistry::Get().UnbindAllWorld();
	UE_LOG(LogTemp, Log, TEXT("[Anjiao] Assembly root (world): unbound all (GameMode EndPlay)."));
}