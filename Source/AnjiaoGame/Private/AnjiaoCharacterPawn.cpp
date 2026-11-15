// Anjiao · AAnjiaoCharacterPawn 实现（C12；SEQ-CHAR-CREATE C8 生成权威，ADR-S-0022 D-2）。
// 灰盒先行：胶囊碰撞 + 组件挂载；零业务规则（装配侧，B-4）。生成只由创建链经装配根 SpawnActor。
#include "AnjiaoCharacterPawn.h"
#include "Character/AnjiaoCharacterComponent.h"
#include "Progression/AnjiaoProgressionComponent.h"
#include "Combat/AnjiaoDamageableComponent.h"
#include "AnjiaoInputCollectorComponent.h"
#include "AnjiaoCharacterMoveComponent.h"
#include "Components/CapsuleComponent.h"

AAnjiaoCharacterPawn::AAnjiaoCharacterPawn()
{
	PrimaryActorTick.bCanEverTick = false; // Pawn 零规则节拍（移动由表现层驱动，规则在 Sim）

	// 灰盒胶囊（正确尺寸碰撞；半径/半高 [技术值] 灰盒先行，资产经 TAB-ASSETS 后期替换，ADR-S-0007）。
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	CapsuleComponent->InitCapsuleSize(34.0f, 88.0f);
	CapsuleComponent->SetCollisionProfileName(TEXT("Pawn"));
	// 根组件须 Movable：CreateDefaultSubobject 默认 Static，静态组件运行时位移被引擎静默忽略。
	CapsuleComponent->SetMobility(EComponentMobility::Movable);
	RootComponent = CapsuleComponent;

	// 模拟层组件（MOD-CHR/MOD-CLS/MOD-CHT；创建链 C8 初始化面，读档 L7 同入口回填）。
	CharacterComponent = CreateDefaultSubobject<UAnjiaoCharacterComponent>(TEXT("Character"));
	ProgressionComponent = CreateDefaultSubobject<UAnjiaoProgressionComponent>(TEXT("Progression"));
	DamageableComponent = CreateDefaultSubobject<UAnjiaoDamageableComponent>(TEXT("Damageable"));

	// 表现层组件（MOD-INP 采集侧 + 移动权威；装配根注入接口）。
	InputCollectorComponent = CreateDefaultSubobject<UAnjiaoInputCollectorComponent>(TEXT("InputCollector"));
	MoveComponent = CreateDefaultSubobject<UAnjiaoCharacterMoveComponent>(TEXT("Move"));
}
