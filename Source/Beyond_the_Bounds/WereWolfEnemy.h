// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyBase.h"
#include "PickupBase.h"
#include "WereWolfEnemy.generated.h"

/**
 * 
 */
UCLASS()
class BEYOND_THE_BOUNDS_API AWereWolfEnemy : public AEnemyBase
{
	GENERATED_BODY()
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	// 적군이 가진 드롭 아이템 정보
	UPROPERTY(EditAnywhere, Category = "Drop")
	TObjectPtr<UItemDefinition> item;
	// 적군이 가진 드롭 아이템 수량
	UPROPERTY(EditAnywhere, Category = "Drop")
	int32 quantity;

	UPROPERTY(EditDefaultsOnly, Category = "Drop")
	TSubclassOf<APickupBase> PickupClass;

	bool checkDropItem = false; //임시
};
