#include "SpawnVolume.h"
#include "Components/BoxComponent.h"

ASpawnVolume::ASpawnVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneComp = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(SceneComp);

	SpawningBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawningBox"));
	SpawningBox->SetupAttachment(SceneComp);
	SpawningBox->SetBoxExtent(FVector(500.0f, 500.0f, 100.0f));
}

FVector ASpawnVolume::GetRandomPointInVolume() const
{
	FVector BoxExtent = SpawningBox->GetScaledBoxExtent();
	FVector BoxOrigin = SpawningBox->GetComponentLocation();

	float RandomX = FMath::FRandRange(-BoxExtent.X, BoxExtent.X);
	float RandomY = FMath::FRandRange(-BoxExtent.Y, BoxExtent.Y);
	float RandomZ = FMath::FRandRange(-BoxExtent.Z, BoxExtent.Z);

	return BoxOrigin + FVector(RandomX, RandomY, RandomZ);
}

void ASpawnVolume::SpawnRandomItem()
{
	if (ItemClasses.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("ItemClasses 배열이 비어 있습니다."));
		return;
	}

	int32 RandomIndex = FMath::RandRange(0, ItemClasses.Num() - 1);
	TSubclassOf<AActor> SelectedClass = ItemClasses[RandomIndex];

	if (!SelectedClass)
	{
		return;
	}

	FVector SpawnLocation = GetRandomPointInVolume();

	GetWorld()->SpawnActor<AActor>(
		SelectedClass,
		SpawnLocation,
		FRotator::ZeroRotator
	);
}

void ASpawnVolume::SpawnItems(int32 SpawnCount)
{
	for (int32 i = 0; i < SpawnCount; i++)
	{
		SpawnRandomItem();
	}
}
