// Anjiao · 战斗与随机枚举子集（C2 实装 61-enums §2.4 的 TYP-DAMAGE-TYPE / TYP-ADVANTAGE；B4 契约）。
// 纪律（L1）：只切成员名，语义一律 ↑ INT-DAMAGE-TYPE / INT-DIE-ROLL，不重列数值。
#pragma once

#include "CoreMinimal.h"

/**
 * TYP-DAMAGE-TYPE（61 §2.4，[契约已定]）。14 成员与需求层 14 类一一对应、顺序即口径。
 * INTERNAL_FAILURE（第 14 类，✅OPEN-0228 已决补入）：只为周期性状态扣血而设；
 * 免疫/抗性/易伤/固定减伤四步对其一律不适用，不可被 API-CHT-004 注入（注入即断言）。
 * 禁止：第 15 种类型；FName/FString 传伤害类型（GWT-CHT-08）；NONE 成员。
 */
UENUM(BlueprintType)
enum class EAnjiaoDamageType : uint8
{
	BLUNT,
	PIERCE,
	SLASH,
	FIRE,
	COLD,
	LIGHTNING,
	ACID,
	POISON,
	FORCE,
	PSYCHIC,
	RADIANT,
	NECROTIC,
	THUNDER,
	INTERNAL_FAILURE
};

/**
 * TYP-ADVANTAGE（61 §2.4，[契约已定]）。三值互斥完备，同时存在按抵消处理（结果 NONE）。
 * 双骰取高/取低全工程仅 API-CHT-DIE 一处实现（INV-01）；禁止第四值、禁止消费方自掷两次再挑。
 * 持久化 N（结算链内瞬时存在）。
 */
UENUM(BlueprintType)
enum class EAnjiaoAdvantage : uint8
{
	NONE,
	ADVANTAGE,
	DISADVANTAGE
};