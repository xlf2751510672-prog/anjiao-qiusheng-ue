// Anjiao · 物品与容器枚举子集（C2 实装 61-enums §2.5 中内容表需要的四条；B5 契约）。
// 纪律（L1 / ADR-S-0011 D-1）：只切成员名；系数、档边界、倍率一律 ↑ 需求层或走 DT_ItemCfg，不重列。
#pragma once

#include "CoreMinimal.h"

/**
 * TYP-SLOT（61 §2.5，[契约已定]）。十三槽（颈槽与护符槽分属两槽，不可互替）。
 * 持久化 Y（作 RUN-EQUIPPED 的键）。禁止第 14 槽、FName/int32 裸下标传槽位、
 * 把"内衬/改造位"当槽位成员（那是实例上的计数）。
 */
UENUM(BlueprintType)
enum class EAnjiaoSlot : uint8
{
	HEAD,
	NECK,
	CLOAK,
	BODY,
	HANDS,
	FEET,
	WAIST,
	RING_L,
	RING_R,
	AMULET,
	MAIN,
	OFF,
	RANGED
};

/**
 * TYP-QUALITY（61 §2.5，[契约已定]）。四档（需求层 v2.1 已改四档，ADR-0029 A1）。
 * 持久化 Y（随 RUN-ITEM-INSTANCE 逐件存）。禁止第五档（"破损"是耐久档 TYP-DURA-BAND，不同轴）。
 * ⚠ UNIQUE 在本枚举＝独特品质档；在 TYP-RARITY＝唯一件，引用必须带枚举名前缀（R7）。
 */
UENUM(BlueprintType)
enum class EAnjiaoQuality : uint8
{
	NORMAL,
	FINE,
	REFINED,
	UNIQUE
};

/**
 * TYP-RARITY（61 §2.5，[契约已定]）。五档，内容表行的固定标签（不随机）。
 * 持久化 N（行标签，由 RowId 查得 ⇒ 存了就是第二事实源）。
 * 禁止写进 RUN-ITEM-INSTANCE、禁止参与数值合成（稀有度只影响投放与获取）、禁止第六档。
 */
UENUM(BlueprintType)
enum class EAnjiaoRarity : uint8
{
	COMMON,
	UNCOMMON,
	RARE,
	VERY_RARE,
	UNIQUE
};

/**
 * TYP-MATERIAL-TIER（61 §2.5，[契约已定]）。五档 M0–M4（生料/加工/精炼/特种/奇物）。
 * 持久化 N（行标签）。只给档不给族名（材质族名权威在需求层 21-building §2.2）。
 */
UENUM(BlueprintType)
enum class EAnjiaoMaterialTier : uint8
{
	M0,
	M1,
	M2,
	M3,
	M4
};