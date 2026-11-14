// Anjiao · MOD-CHR 属性纯函数集（C4；API-CHR-002 / API-CHR-012）。
// 落点说明（同 AnjiaoTimeRules / 21-world §4 修正注）：模块卡 22 §4 原写「AnjiaoCore 头、AnjiaoSim 实现」。
// ANJIAOCORE_API 导出的自由函数必须在导出模块内实现——跨模块定义触发 MSVC C4273 dll 链接不一致；
// 本函数集无状态、零 Sim 依赖，故声明与实现同落 AnjiaoCore。契约签名零改动，落点调整记第四十七批回执。
// 纪律：数值/公式一律 ↑ INT-ATTR-MOD / INT-RING-TIER，不重抄阈值、不填 ⛔ 值；零随机、零副作用。
#pragma once

#include "CoreMinimal.h"
#include "State/AnjiaoCharacterState.h"

namespace AnjiaoAttributeRules
{
	/**
	 * API-CHR-002：属性调整值 = floor((Score − 10) / 2)（↑ INT-ATTR-MOD）。
	 * 不设硬顶：Score>30 照常计算（mod/作弊推到 30 以上不拦截）；Score<1 为域下越界 → 断言。
	 * 显式 floor（引擎 FMath::DivideAndRoundDown 对负数向零截断，会算错 Score=1 → −4.5 须 −5）。
	 */
	ANJIAOCORE_API int32 AbilityModifierOf(int32 Score);

	/**
	 * API-CHR-012：偏高/偏低阶环位划分（↑ INT-RING-TIER，OPEN-0025 ✅ 奇数归偏高）。
	 * 偏高 = ⌊N/2⌋+1 … N（共 ⌈N/2⌉ 档）；偏低 = 1 … ⌊N/2⌋。N∈[1,6]，越界断言。
	 * N=1 时偏低为空（LowTo=0 < LowFrom=1），偏高=1…1。
	 */
	ANJIAOCORE_API FAnjiaoRingTierSplit GetRingTierSplit(int32 MaxSlotLevel);
}