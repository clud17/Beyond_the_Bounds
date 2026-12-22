#include "EnemyBase.h"
#include "HealthComponent.h"
#include "PickupBase.h"

// Sets default values
AEnemyBase::AEnemyBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// health system Component
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

// Called when the game starts or when spawned
void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();

	// HealthComp에서 broadcast된 함수를 구독
	if (HealthComponent)
	{
		HealthComponent->DeathDelegate.AddUObject(this, &AEnemyBase::HandleDeath);
	}
}

void AEnemyBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (HealthComponent)
	{
		HealthComponent->DeathDelegate.RemoveAll(this);
	}
	Super::EndPlay(EndPlayReason);
}

// 적군이 사망했을 때 실행되는 구독 함수
void AEnemyBase::HandleDeath()
{
	UWorld* World = GetWorld();

	// 아이템 클래스가 없거나 월드가 존재하지 않으면 적 삭제, return 
	if (!World || !PickupClass)
	{
		Destroy();
		return;
	}

	// 아이템의 수량 0개를 가지고 있다면 적 삭제, return
	if (quantity <= 0)
	{
		Destroy();
		return;
	}

	// 아이템 스폰
	APickupBase* Pickup = World->SpawnActorDeferred<APickupBase>(PickupClass, GetActorTransform());

	// 아이템의 정보값을 전달
	Pickup->item = item;
	Pickup->quantity = quantity;

	// 아이템 스폰 끝
	Pickup->FinishSpawning(GetActorTransform());

	// 아이템 삭제
	Destroy();
}
