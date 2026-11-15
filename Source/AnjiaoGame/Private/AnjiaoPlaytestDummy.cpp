// Anjiao · AAnjiaoPlaytestDummy 实现 — [玩测脚手架] 灰盒假人（第五十九批）。
// 灰盒方块 + 碰撞（ADR-S-0007）；可伤组件身份/HP 由会话脚手架经既有 API 注入（零自创数值）。
#include "AnjiaoPlaytestDummy.h"
#include "Combat/AnjiaoDamageableComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AAnjiaoPlaytestDummy::AAnjiaoPlaytestDummy()
{
	PrimaryActorTick.bCanEverTick = false; // 假人零节拍（受击经管线事件驱动）

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = MeshComponent;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		MeshComponent->SetStaticMesh(CubeMesh.Object);
	}
	MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));

	DamageableComponent = CreateDefaultSubobject<UAnjiaoDamageableComponent>(TEXT("Damageable"));
}