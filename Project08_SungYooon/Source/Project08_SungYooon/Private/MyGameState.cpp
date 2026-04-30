#include "MyGameState.h"

AMyGameState::AMyGameState()
{
	Score = 0;
	CurrentLevel = 1;
	CurrentWave = 1;
	RemainingTime = 0.0f;
	PlayerHP = 100.0f;
}

void AMyGameState::AddScore(int32 Amount)
{
	Score += Amount;
}

void AMyGameState::SetWaveInfo(int32 NewLevel, int32 NewWave)
{
	CurrentLevel = NewLevel;
	CurrentWave = NewWave;
}

void AMyGameState::SetRemainingTime(float NewTime)
{
	RemainingTime = NewTime;
}

void AMyGameState::SetPlayerHP(float NewHP)
{
	PlayerHP = NewHP;
}