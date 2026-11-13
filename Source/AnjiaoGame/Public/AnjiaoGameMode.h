// Anjiao · GameMode for M_Principal (C1, ARC-TOPOLOGY D-4/D-7 assembly side).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AnjiaoGameMode.generated.h"

/**
 * AAnjiaoGameMode — M_Principal 的 GameMode（DefaultEngine.ini GlobalDefaultGameMode 接线）。
 * 装配侧 only（B-4：AnjiaoGame 零业务规则）。
 *
 * ⛔ 接缝：角色 Pawn 生成权威归本类（ARC-OWNERSHIP D-4 / SEQ-CHAR-CREATE C7 步，
 * ADR-S-0022 D-2），实装归 C4/C8+；DefaultPawnClass 暂留引擎默认，不猜值（L3）。
 */
UCLASS()
class ANJIAOGAME_API AAnjiaoGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAnjiaoGameMode();

	//~ Begin AActor interface
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~ End AActor interface

	//~ Begin AGameModeBase interface
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	//~ End AGameModeBase interface
};