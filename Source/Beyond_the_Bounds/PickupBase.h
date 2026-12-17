#pragma once

#include "Components/SphereComponent.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickupBase.generated.h"

class UItemDefinition;

UCLASS()
class BEYOND_THE_BOUNDS_API APickupBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APickupBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	


	// 땅에 떨어진 아이템 정보
	UPROPERTY(EditAnywhere, Category = "PickupItem")
	TObjectPtr<UItemDefinition> item;
	// 땅에 떨어진 아이템 수량
	UPROPERTY(EditAnywhere, Category = "PickupItem")
	int32 quantity;

	// 땅에 떨어진 아이템의 메시 컴포넌트
	UPROPERTY(VisibleDefaultsOnly, Category = "Pickup | Mesh")
	TObjectPtr<UStaticMeshComponent> PickupMeshComponent;
	// 땅에 떨어진 아이템의 충돌 범위 컴포넌트
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup | Components")
	TObjectPtr<USphereComponent> SphereComponent;

	// 아이템의 정보를 초기화하는 함수
	void InitializePickup();

};
