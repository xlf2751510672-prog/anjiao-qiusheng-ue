// Anjiao · AAnjiaoPlaytestDummy — [玩测脚手架] 灰盒假人（第五十九批；验收走查的攻击目标）。
// 非正式怪物生成（B13 归正式批）：真实生物行 ID + 实例号寻址，可伤组件经既有 API-CHT 登记口注册；
// HP/AC 全读内容行（零自创数值）；不入存档面（玩测临时物，读档校验只覆盖已登记面）。
// 灰盒先行（ADR-S-0007）：引擎默认方块 + 碰撞，资产经 TAB-ASSETS 后期替换。
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AnjiaoPlaytestDummy.generated.h"

class UAnjiaoDamageableComponent;
class UStaticMeshComponent;

UCLASS()
class ANJIAOGAME_API AAnjiaoPlaytestDummy : public AActor
{
	GENERATED_BODY()

public:
	AAnjiaoPlaytestDummy();

	/** 可伤组件（HP 唯一 writer 仍是组件自身；本 Actor 只挂宿主）。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Anjiao|Playtest")
	TObjectPtr<UAnjiaoDamageableComponent> DamageableComponent;

	/** 灰盒网格（引擎默认方块；资产后期替换）。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Anjiao|Playtest")
	TObjectPtr<UStaticMeshComponent> MeshComponent;
};