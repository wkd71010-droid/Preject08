#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MyGameState.generated.h"

UCLASS()
class PROJECT08_SUNGYOOON_API AMyGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AMyGameState();

	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	int32 Score;

	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	int32 CurrentLevel;

	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	int32 CurrentWave;

	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	float RemainingTime;

	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	float PlayerHP;

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void AddScore(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetWaveInfo(int32 NewLevel, int32 NewWave);

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetRemainingTime(float NewTime);

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetPlayerHP(float NewHP);
};