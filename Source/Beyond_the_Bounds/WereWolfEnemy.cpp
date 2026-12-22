// Fill out your copyright notice in the Description page of Project Settings.

#include "WereWolfEnemy.h"
#include "HealthComponent.h"
#include "PickupBase.h"


void AWereWolfEnemy::BeginPlay()
{
	Super::BeginPlay();

}

void AWereWolfEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HealthComponent->currentHealth <= 20 && !checkDropItem)
	{
		checkDropItem = true;
		UWorld* World = GetWorld();
		APickupBase* Pickup = World->SpawnActorDeferred<APickupBase>(PickupClass, GetActorTransform());

		Pickup->item = item;
		Pickup->quantity = quantity;

		Pickup->FinishSpawning(GetActorTransform());
	}
}