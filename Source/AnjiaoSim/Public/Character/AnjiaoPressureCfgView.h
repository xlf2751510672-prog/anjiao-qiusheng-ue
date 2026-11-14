// Anjiao · DT_PressureCfg 启动期只读视图（C4；MOD-CHR 技术配置，仿 FAnjiaoCalendarView 手法）。
// 普通 C++ 结构（非 USTRUCT）：不进 GC/存档；唯一 writer = 启动期受检加载（生产）或测试夹具注入口。
// 纪律：本视图只装「行值拷贝 + 索引」，零规则零派生；档/效果/周期判定在 UAnjiaoCharacterComponent（读视图）。
// 生产路径经共享受检加载器 AnjiaoCheckedTableLoad；缺被引用行 / RATE 行 RoundingMode 缺 → 启动断言报 OPEN-0223（GWT-ATTR-08）。
#pragma once

#include "CoreMinimal.h"
#include "Data/AnjiaoCharacterEnums.h"
#include "Data/AnjiaoPressureCfgRow.h"

struct FAnjiaoPressureCfgView
{
	/** 全部行按 Id 索引（值拷贝；改名即断链，62 §2.11）。 */
	TMap<FName, FAnjiaoPressureCfgRow> Rows;

	/** 每压力的 BAND_EDGE 行（按 Lower 升序），档派生用；建视图时一次成型。 */
	TMap<EAnjiaoPressureId, TArray<FAnjiaoPressureCfgRow>> BandRows;

	/** 视图成型标记（启动断言通过后才 true；未就绪不得用于派生）。 */
	bool bReady = false;

	const FAnjiaoPressureCfgRow* FindRow(FName Id) const { return Rows.Find(Id); }

	/** 取某压力的档边界行集（无则空；调用方负责缺行断言）。 */
	const TArray<FAnjiaoPressureCfgRow>* FindBandRows(EAnjiaoPressureId Pressure) const { return BandRows.Find(Pressure); }
};

/**
 * DT_PressureCfg 行 ID 常量（结构，非数值；62 §2.11 命名规则 PRS-<Kind 简名>-<域>-<档>）。
 * 行 ID 是「读哪一行」的键，值本身 ⛔OPEN-0008 由内容批次落表。本命名集是 C4 [技术值] 选择（记回执）；
 * 改名即断链（PeriodNextDueSimSeconds 的键、41 守卫都读它）。裸字面量阈值/周期/倍率禁止出现在组件代码（GWT-ATTR-09）。
 */
namespace AnjiaoPressureCfgIds
{
	// 档边界（13 行；BAND_EDGE 简写 BAND）
	inline const FName BandHungerSated = FName(TEXT("PRS-BAND-HUNGER-SATED"));
	inline const FName BandHungerStable = FName(TEXT("PRS-BAND-HUNGER-STABLE"));
	inline const FName BandHungerLow = FName(TEXT("PRS-BAND-HUNGER-LOW"));
	inline const FName BandHungerVeryLow = FName(TEXT("PRS-BAND-HUNGER-VERYLOW"));
	inline const FName BandHungerCritical = FName(TEXT("PRS-BAND-HUNGER-CRITICAL"));
	inline const FName BandHungerEmpty = FName(TEXT("PRS-BAND-HUNGER-EMPTY"));
	inline const FName BandVigorReady = FName(TEXT("PRS-BAND-VIGOR-READY"));
	inline const FName BandVigorExhausted = FName(TEXT("PRS-BAND-VIGOR-EXHAUSTED"));
	inline const FName BandSanityStable = FName(TEXT("PRS-BAND-SANITY-STABLE"));
	inline const FName BandSanityStrained = FName(TEXT("PRS-BAND-SANITY-STRAINED"));
	inline const FName BandSanityUnnerved = FName(TEXT("PRS-BAND-SANITY-UNNERVED"));
	inline const FName BandSanityFragile = FName(TEXT("PRS-BAND-SANITY-FRAGILE"));
	inline const FName BandSanityBroken = FName(TEXT("PRS-BAND-SANITY-BROKEN"));

	// 周期（PERIOD；Numer=周期秒，Denum=1）
	inline const FName PeriodVigorRegen = FName(TEXT("PRS-PERIOD-VIGOR-REGEN"));
	inline const FName PeriodHungerMetabolism = FName(TEXT("PRS-PERIOD-HUNGER-METABOLISM"));
	inline const FName PeriodHungerHp = FName(TEXT("PRS-PERIOD-HUNGER-HP"));
	inline const FName PeriodSanityDark = FName(TEXT("PRS-PERIOD-SANITY-DARK"));

	// 速率（RATE；体力恢复分子基值/分母/取整口径，OPEN-0223 ✅ ACCUMULATE）
	inline const FName RateVigorRegen = FName(TEXT("PRS-RATE-VIGOR-REGEN"));

	// 封顶（CAP）
	inline const FName CapHungerDaily = FName(TEXT("PRS-CAP-HUNGER-DAILY"));
	inline const FName CapSanityDaily = FName(TEXT("PRS-CAP-SANITY-DAILY"));
	inline const FName CapHungerBase = FName(TEXT("PRS-CAP-HUNGER-BASE"));
	inline const FName CapVigorBase = FName(TEXT("PRS-CAP-VIGOR-BASE"));
	inline const FName CapSanityBase = FName(TEXT("PRS-CAP-SANITY-BASE"));
	inline const FName CapCarryPerStr = FName(TEXT("PRS-CAP-CARRY-PERSTR"));
	inline const FName CapHungerMetaBase = FName(TEXT("PRS-CAP-HUNGER-METABASE"));
	inline const FName CapHungerHpAmt = FName(TEXT("PRS-CAP-HUNGER-HPAMT"));

	// 倍率（MULT；Numer/Denum 定点，设计点①）
	inline const FName MultCapPerMod = FName(TEXT("PRS-MULT-CAP-PERMOD"));
	inline const FName MultHungerMetaPerMod = FName(TEXT("PRS-MULT-HUNGER-METAPERMOD"));
	inline const FName MultLongRestMetabolism = FName(TEXT("PRS-MULT-LONGREST-METABOLISM"));
	inline const FName MultVigorDoubled = FName(TEXT("PRS-MULT-VIGOR-DOUBLED"));
	inline const FName MultVigorHalved = FName(TEXT("PRS-MULT-VIGOR-HALVED"));
	inline const FName MultCarryStop = FName(TEXT("PRS-MULT-CARRY-STOP"));

	// 开关（FLAG；Numer≠0 为真）
	inline const FName FlagSanityDecay = FName(TEXT("PRS-FLAG-SANITY-DECAY"));
	inline const FName FlagOverloadDrain = FName(TEXT("PRS-FLAG-OVERLOAD-DRAIN"));
	inline const FName FlagSpawnRoll = FName(TEXT("PRS-FLAG-SPAWN-ROLL"));
}