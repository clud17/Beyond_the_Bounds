#include "PickupBase.h"
#include "Net/UnrealNetwork.h"
#include "ItemDefinition.h"

// Sets default values
APickupBase::APickupBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 액터 Replication 활성화
	bReplicates = true;

	// 땅에 떨어진 아이템의 메시 컴포넌트 설정
	PickupMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
	check(PickupMeshComponent != nullptr);
	// 땅에 떨어진 아이템의 메시 컴포넌트와 충돌 범위 컴포넌트를 생성 // 사실 없어도 될거같음
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	check(SphereComponent != nullptr);
	// 스피어 컴포넌트를 메시 컴포넌트에 부착
	SphereComponent->SetupAttachment(PickupMeshComponent);
	// 스피어 컴포넌트의 충돌 범위를 설정
	SphereComponent->SetSphereRadius(32.f);
}

// Called when the game starts or when spawned
void APickupBase::BeginPlay()
{
	Super::BeginPlay();


	InitializePickup();
}

// 아이템과 수량 리플리케이션
void APickupBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APickupBase, item);
	DOREPLIFETIME(APickupBase, quantity);
}

void APickupBase::OnRep_PickupItems() 
{
	UE_LOG(LogTemp, Warning, TEXT("OnRep: PickupBase updated"));

	InitializePickup();
}

void APickupBase::InitializePickup()
{
	// 아이템 정보가 유효한지 확인
	if (!item) return;
	
	if (item->WorldMesh.IsValid())
	{
		PickupMeshComponent->SetStaticMesh(item->WorldMesh.Get());
	}
}
