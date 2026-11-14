// Anjiao · AnjiaoAttributeRules 实现（C4；纯函数集，声明与实现同在 AnjiaoCore，C4273 约束）。
// 全部无状态、零随机、零副作用；公式 ↑ INT-ATTR-MOD / INT-RING-TIER，不重抄阈值。
#include "Services/AnjiaoAttributeRules.h"

namespace AnjiaoAttributeRules
{
	int32 AbilityModifierOf(int32 Score)
	{
		// 域下越界（<1）是数据错误；不设硬顶 ⇒ Score>30 不拦截、照常计算（↑ INT-ATTR-MOD）。
		checkf(Score >= 1, TEXT("API-CHR-002 AbilityModifierOf: Score=%d 低于值域下界 1（INT-ATTR-MOD）"), Score);

		const int32 Diff = Score - 10;
		int32 Quot = Diff / 2; // C++ 整数除法向零截断
		// 显式 floor：负奇数须再减 1（−9/2 截断 −4 → floor −5）。不用 FMath::DivideAndRoundDown（向零）。
		if (Diff < 0 && (Diff % 2) != 0)
		{
			--Quot;
		}
		return Quot;
	}

	FAnjiaoRingTierSplit GetRingTierSplit(int32 MaxSlotLevel)
	{
		// 本作最高 6 环；N≥1（无环位不是合法输入）。越界断言，不静默钳制。
		checkf(MaxSlotLevel >= 1 && MaxSlotLevel <= 6,
			TEXT("API-CHR-012 GetRingTierSplit: MaxSlotLevel=%d 越界 [1,6]（INT-RING-TIER）"), MaxSlotLevel);

		FAnjiaoRingTierSplit Split;
		Split.MaxSlotLevel = MaxSlotLevel;
		const int32 Half = MaxSlotLevel / 2; // ⌊N/2⌋（N≥1 ⇒ 非负，截断即 floor）
		Split.LowFrom = 1;
		Split.LowTo = Half;            // N=1 时 Half=0 ⇒ 偏低为空（LowTo<LowFrom）
		Split.HighFrom = Half + 1;     // 奇数多出的那一档归偏高（OPEN-0025 ✅）
		Split.HighTo = MaxSlotLevel;
		return Split;
	}
}