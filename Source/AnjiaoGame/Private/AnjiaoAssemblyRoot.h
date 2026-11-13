// Anjiao · the single assembly root (C1, ARC-TOPOLOGY D-7). Private to AnjiaoGame.
#pragma once

#include "CoreMinimal.h"

class UWorld;

/**
 * AnjiaoAssemblyRoot — 装配根唯一（ARC-TOPOLOGY D-7）.
 *
 * The ONLY place in the whole project where API implementation pointers are assigned
 * (ANJIAO_BIND_API_* call sites; enforced by Scripts/topo_check.py, criterion D-7).
 * Holds no business rules (B-4): injection + lifecycle hooks only.
 *
 * Two scopes mirror ARC-OWNERSHIP D-1 host levels:
 *  - Process: assembled at UAnjiaoGameInstance::Init, released at Shutdown.
 *    Hosts = GameInstance-level Subsystems (D-2 whitelist: clock / save session / snapshots).
 *  - World: assembled at AAnjiaoGameMode::InitGame, released at EndPlay.
 *    Hosts = World-level Subsystems (dice / combat / items / facilities / ecology / ...).
 *
 * C1 status: bind tables are EMPTY by design — no API implementation exists yet.
 * Each owning batch (C2~C12, 04-BACKLOG 第二之二章) adds its binds HERE, never elsewhere.
 * Unbound services assert-and-report at Resolve time (L3: no guessed values).
 */
namespace AnjiaoAssemblyRoot
{
	void AssembleProcess();
	void DisassembleProcess();
	void AssembleWorld(UWorld* World);
	void DisassembleWorld();
}