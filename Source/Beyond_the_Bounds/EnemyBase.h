#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PickupBase.h"
#include "EnemyBase.generated.h"

class UHealthComponent;

UCLASS()
class BEYOND_THE_BOUNDS_API AEnemyBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyBase();

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	TObjectPtr<UHealthComponent> HealthComponent;
	

	void HandleDeath();

	// 적군이 가진 드롭 아이템 정보
	UPROPERTY(EditAnywhere, Category = "Drop")
	TObjectPtr<UItemDefinition> item;
	// 적군이 가진 드롭 아이템 수량
	UPROPERTY(EditAnywhere, Category = "Drop")
	int32 quantity;

	UPROPERTY(EditDefaultsOnly, Category = "Drop")
	TSubclassOf<APickupBase> PickupClass;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float moveSpeed = 300.0f;

};
