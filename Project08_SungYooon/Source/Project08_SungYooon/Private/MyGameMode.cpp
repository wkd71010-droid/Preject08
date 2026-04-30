#include "MyGameMode.h"
#include "MyGameState.h"
#include "Engine/Engine.h"
#include "SpawnVolume.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"

AMyGameMode::AMyGameMode()
{
	GameStateClass = AMyGameState::StaticClass();

	CurrentLevelIndex = 0;

	LevelNames.Add("PJ08_Map1");
	LevelNames.Add("PJ08_Map2");
	LevelNames.Add("PJ08_Map3");

	WaveDataList.Add(FWaveData(10.0f, 5));
	WaveDataList.Add(FWaveData(8.0f, 8));
	WaveDataList.Add(FWaveData(6.0f, 12));
}

void AMyGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UUserWidget>(GetWorld(), HUDWidgetClass);

		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}

	StartWave();
}

void AMyGameMode::StartWave()
{
	if (!WaveDataList.IsValidIndex(CurrentWaveIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("유효하지 않은 WaveIndex입니다."));
		return;
	}

	FWaveData CurrentWaveData = WaveDataList[CurrentWaveIndex];

	int32 DisplayWaveNumber = CurrentWaveIndex + 1;

	AMyGameState* MyGameState = GetGameState<AMyGameState>();

	if (MyGameState)
	{
		MyGameState->SetWaveInfo(1, DisplayWaveNumber);
		MyGameState->SetRemainingTime(CurrentWaveData.WaveTime);
	}

	//FString WaveMessage = FString::Printf(
	//	TEXT("Wave %d 시작! 시간: %.0f초 / 아이템: %d개"),
	//	DisplayWaveNumber,
	//	CurrentWaveData.WaveTime,
	//	CurrentWaveData.SpawnCount
	//);

	//UE_LOG(LogTemp, Warning, TEXT("%s"), *WaveMessage);

	//if (GEngine)
	//{
	//	GEngine->AddOnScreenDebugMessage(
	//		-1,
	//		3.0f,
	//		FColor::Green,
	//		WaveMessage
	//	);
	//}

	TArray<AActor*> FoundSpawnVolumes;

	UGameplayStatics::GetAllActorsOfClass(
		this,
		ASpawnVolume::StaticClass(),
		FoundSpawnVolumes
	);

	for (AActor* Actor : FoundSpawnVolumes)
	{
		ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(Actor);

		if (SpawnVolume)
		{
			SpawnVolume->SpawnItems(CurrentWaveData.SpawnCount);
		}
	}

	GetWorldTimerManager().SetTimer(
		WaveTimerHandle,
		this,
		&AMyGameMode::EndWave,
		CurrentWaveData.WaveTime,
		false
	);

	GetWorldTimerManager().SetTimer(
		CountdownTimerHandle,
		this,
		&AMyGameMode::UpdateCountdown,
		1.0f,
		true
	);
}

void AMyGameMode::UpdateCountdown()
{
	AMyGameState* MyGameState = GetGameState<AMyGameState>();

	if (!MyGameState)
	{
		return;
	}

	float NewTime = MyGameState->RemainingTime - 1.0f;
	MyGameState->SetRemainingTime(FMath::Max(NewTime, 0.0f));

	UE_LOG(LogTemp, Warning, TEXT("남은 시간: %.0f"), MyGameState->RemainingTime);
}

void AMyGameMode::EndWave()
{
	GetWorldTimerManager().ClearTimer(CountdownTimerHandle);

	int32 DisplayWaveNumber = CurrentWaveIndex + 1;

	FString EndMessage = FString::Printf(TEXT("Wave %d 종료!"), DisplayWaveNumber);

	UE_LOG(LogTemp, Warning, TEXT("%s"), *EndMessage);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			3.0f,
			FColor::Yellow,
			EndMessage
		);
	}

	StartNextWave();
}

void AMyGameMode::StartNextWave()
{
	CurrentWaveIndex++;

	if (CurrentWaveIndex >= WaveDataList.Num())
	{
		CurrentLevelIndex++;

		if (CurrentLevelIndex >= LevelNames.Num())
		{
			UE_LOG(LogTemp, Warning, TEXT("게임 클리어!"));
			return;
		}

		UGameplayStatics::OpenLevel(
			GetWorld(),
			LevelNames[CurrentLevelIndex]
		);

		return;
	}

	StartWave();
}