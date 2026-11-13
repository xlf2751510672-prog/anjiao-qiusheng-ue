// Anjiao · GameMode for M_Principal (C1, ARC-TOPOLOGY D-4/D-7 assembly side).
#include "AnjiaoGameMode.h"
#include "AnjiaoAssemblyRoot.h"

AAnjiaoGameMode::AAnjiaoGameMode()
{
	// C1：只做装配接线。角色 Pawn 生成权威 = ⛔ 接缝（C4/C8+，见头注），不猜 DefaultPawnClass（L3）。
}

void AAnjiaoGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	// World 域装配（D-7 唯一装配根；进程域已在 UAnjiaoGameInstance::Init 装好）。
	AnjiaoAssemblyRoot::AssembleWorld(GetWorld());
}

void AAnjiaoGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// World 域解绑（先于 Super，保证卸载前收回引用；ARC-OWNERSHIP D-6）。
	AnjiaoAssemblyRoot::DisassembleWorld();

	Super::EndPlay(EndPlayReason);
}