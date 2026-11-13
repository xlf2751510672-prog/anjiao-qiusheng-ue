// Anjiao · 时间空间枚举子集（C2 实装 61-enums §2.1 的 TYP-REGION-DIFFICULTY；B2 契约）。
// 纪律（L1）：本文件只切成员名，语义与加值一律 ↑ 需求层 INT-ZONE-DIFFICULTY，不重列。
#pragma once

#include "CoreMinimal.h"

/**
 * TYP-REGION-DIFFICULTY（61 §2.1，[契约已定]）。持久化 N（位置查得的派生档）。
 * UNDEFINED = 位置不在任何分区，不得当作最低档使用（API-WRL-009 失败语义）。
 * 禁止按玩家等级动态升降档（需求层已定"敌人不随玩家等级缩放"）。
 * 与 TYP-DIFFICULTY（游戏模式两档，B10）两轴不得互填（R7）。
 */
UENUM(BlueprintType)
enum class EAnjiaoRegionDifficulty : uint8
{
	ZONE_LV1_4,
	ZONE_LV5_8,
	ZONE_LV9_12,
	UNDEFINED
};