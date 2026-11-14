// Anjiao · AAnjiaoCharacterPawn — 角色 Pawn（C12；SEQ-CHAR-CREATE C8 生成权威，ADR-S-0022 D-2）。
// 灰盒先行（ADR-S-0007）：引擎默认胶囊 + 正确尺寸碰撞，资产经 TAB-ASSETS 后期替换。
// 组件挂载（创建链 C8 / 读档 L7 同一入口）：MOD-CHR 角色组件 + MOD-CLS 成长组件 + MOD-CHT 可伤组件
//   + 采集组件 + 移动组件（AnjiaoPresentation）。Pawn 本身零业务规则（装配侧，B-4）。
// 生成权威唯一：只由创建链 C8 经装配根 SpawnActor（读档 L7 走同一入口，GWT-CREATE-05）；
//   MOD-CHR/MOD-CLS 内零 SpawnActor（I-C7）。
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "AnjiaoCharacterPawn.generated.h"

class UAnjiaoCharacterComponent;
class UAnjiaoProgressionComponent;
class UAnjiaoDamageableComponent;
class UAnjiaoInputCollectorComponent;
class UAnjiaoCharacterMoveComponent;
class UCapsuleComponent;

UCLASS()
class ANJIAOGAME_API AAnjiaoCharacterPawn : public APawn
{
	GENERATED_BODY()

public:
	AAnjiaoCharacterPawn();

	/** 角色组件（MOD-CHR；创建链挂，读档同入口）。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Anjiao|Character")
	TObjectPtr<UAnjiaoCharacterComponent> CharacterComponent;

	/** 成长组件（MOD-CLS）。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Anjiao|Character")
	TObjectPtr<UAnjiaoProgressionComponent> ProgressionComponent;

	/** 可伤组件（MOD-CHT；HP 唯一 writer）。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Anjiao|Character")
	TObjectPtr<UAnjiaoDamageableComponent> DamageableComponent;

	/** 采集组件（MOD-INP 采集侧；Enhanced Input → 意图）。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Anjiao|Character")
	TObjectPtr<UAnjiaoInputCollectorComponent> InputCollectorComponent;

	/** 移动组件（MOD-INP 移动权威）。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Anjiao|Character")
	TObjectPtr<UAnjiaoCharacterMoveComponent> MoveComponent;

	/** 灰盒胶囊碰撞（正确尺寸；资产后期替换）。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Anjiao|Character")
	TObjectPtr<UCapsuleComponent> CapsuleComponent;
};
