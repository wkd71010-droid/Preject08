#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameMode.generated.h"

class UUserWidget;

USTRUCT(BlueprintType)
struct FWaveData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
	float WaveTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
	int32 SpawnCount;

	FWaveData()
	{
		WaveTime = 10.0f;
		SpawnCount = 5;
	}

	FWaveData(float InWaveTime, int32 InSpawnCount)
	{
		WaveTime = InWaveTime;
		SpawnCount = InSpawnCount;
	}
};

UCLASS()
class PROJECT08_SUNGYOOON_API AMyGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMyGameMode();

	virtual void BeginPlay() override;

protected:
	int32 CurrentWaveIndex;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wave")
	TArray<FWaveData> WaveDataList;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

	UPROPERTY()
	UUserWidget* HUDWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
	TArray<FName> LevelNames;

	int32 CurrentLevelIndex;

	FTimerHandle WaveTimerHandle;
	FTimerHandle CountdownTimerHandle;

	void StartWave();
	void EndWave();
	void StartNextWave();
	void UpdateCountdown();
};