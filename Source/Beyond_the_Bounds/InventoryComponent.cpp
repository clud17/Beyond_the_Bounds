
#include "InventoryComponent.h"
#include "Net/UnrealNetwork.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	// 액터 컴포넌트 Replication 활성화
	SetIsReplicatedByDefault(true);
}
void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

}
void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UInventoryComponent, InventoryItems);
}

void UInventoryComponent::OnRep_InventoryItems() 
{
	// Replication된 InventoryItems 값이 변경될 때 호출되는 함수
	UE_LOG(LogTemp, Warning, TEXT("OnRep: InventoryItems updated"));
}

// Character에서 interact 시 호출되는 아이템 추가 함수
void UInventoryComponent::AddItem(UItemDefinition* Item, int32& Quantity)
{
	if (!Item || Quantity <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid item or quantity"));
		return;
	}
	
	// 이미 인벤토리에 존재하는 아이템인지 확인
	// 주소를 반환하기 때문에 FindItem 함수에서 반환된 포인터를 사용하여 수량을 증가시킬 수 있음
	FInventoryItem* ExistingItem = FindItem(Item);
	if (ExistingItem)
	{
		// 수량이 최대 중첩 갯수를 초과할 때
		if (ExistingItem->quantity + Quantity > ExistingItem->items->MaxStack)
		{
			// 최대 수량만큼 아이템을 빼고 난 후 남은 Quantity(매개변수)의 수량
			int32 updatedQuantity = ExistingItem->quantity + Quantity - ExistingItem->items->MaxStack;

			int32 availableQuantity = ExistingItem->items->MaxStack - ExistingItem->quantity;
			ExistingItem->quantity += availableQuantity;

			// Quantity(매개변수)업데이트
			Quantity = updatedQuantity;

			return;
		}

		// 아이템을 수량이 최대 중첩 갯수를 받을 수 있을 때
		ExistingItem->quantity += Quantity;
		Quantity = 0;

		return;
	}
	// 인벤에 존재 하지 않는 아이템일 때
	else 
	{
		// 아이템이 최대 수량을 넘을 때
		if (Quantity > Item->MaxStack) 
		{
			Quantity -= Item->MaxStack;
			InventoryItems.Add(FInventoryItem{ Item, Item->MaxStack });
		}
		// 아이템이 최대 수량을 *넘지*않을 때
		else
		{
			InventoryItems.Add(FInventoryItem{ Item, Quantity });
			Quantity = 0;
		}
		
	}
	SortInventoryByID();
}

// 아이템 제거 함수
void UInventoryComponent::RemoveItem(UItemDefinition* Item, int32 Quantity) 
{
	if (!Item || Quantity <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid item or quantity"));
		return;
	}
	
	FInventoryItem* ExistingItem = FindItem(Item);
	if (ExistingItem)
	{
		if (ExistingItem->quantity >= Quantity) // 현재 가지고 있는 아이템 수량이 요구하는 아이템보다 많을 때
		{
			ExistingItem->quantity -= Quantity;

			// 아이템 수량이 0 이하면 인벤토리에서 삭제
			InventoryItems.RemoveAll([](const FInventoryItem& Invenitem)
				{
					return Invenitem.quantity <= 0;
				});
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("You dont have amount of quantity"));
		}
	}
}

// InventoryComponent에서 사용할 아이템 찾기 함수 (ID 기반 Find)
FInventoryItem* UInventoryComponent::FindItem(const UItemDefinition* Item)
{
	// 유효성 검사
	if (!Item) return nullptr;

	for (int i = 0; i < InventoryItems.Num(); i++) {
		if (InventoryItems[i].items)  // 유효성 검사
		{
			if (InventoryItems[i].items->ID == Item->ID) {
				return &InventoryItems[i]; // 아이템의 주소 반환
			}
		}
	}
	return nullptr;
}

// 인벤토리 내부를 ID 순서대로 정렬
void UInventoryComponent::SortInventoryByID()
{
	InventoryItems.Sort([](const FInventoryItem& A, const FInventoryItem& B)
		{	return A.items->ID < B.items->ID;}
	);
}

// 아이템 조합 함수
void UInventoryComponent::CraftItem(FName RecipeName)
{
	// 서버 권위 검사
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	if (!CraftingTable) return;

	// FindRow를 통해 조합법을 찾아서, 이 조합법에 맞는 크래프팅 실행 // AddItem()에서 수량을 변경하지 못하도록 const로 선언
	const FItemRecipe* ItemRecipe;
	ItemRecipe = CraftingTable->FindRow<FItemRecipe>(RecipeName, TEXT("CraftItem"));

	// 조합이 가능한지 확인하는 변수
	bool canCraft;
	canCraft = AvailableCraft(RecipeName);

	// 수량이 부족하지 않고 조합이 가능할 때, 재료 삭제 후 아이템 추가
	if (ItemRecipe && canCraft) 
	{
		// 조합법에 있는 재료들을 순회하면서 조합 실행
		for (int i = 0; i < ItemRecipe->ingredients.Num(); i++) 
		{
			RemoveItem(ItemRecipe->ingredients[i].items, ItemRecipe->ingredients[i].quantity);
		}
		
		// additem()에 전달하기 위한 임시 변수
		int32 RemainingQuantity = ItemRecipe->ResultQuantity;
		AddItem(ItemRecipe->item, RemainingQuantity);
	}
}

bool UInventoryComponent::AvailableCraft(FName RecipeName)
{
	if (!CraftingTable) return false;

	const FItemRecipe* ItemRecipe;
	ItemRecipe = CraftingTable->FindRow<FItemRecipe>(RecipeName, TEXT("CraftItem"));

	// 조합법을 찾을 수 없으면 fasle
	if (!ItemRecipe) return false;

	// -재료의 아이템과 현재 인벤토리 아이템의 수량을 비교해서-
	for (int i = 0; i < ItemRecipe->ingredients.Num(); i++) 
	{
		const FInventoryItem* ExistingItem = FindItem(ItemRecipe->ingredients[i].items);

		// 조합법에 없는 아이템을 찾으면 false
		if (!ExistingItem) return false;

		// 현재 인벤에 있는 아이템 수량이 재료만큼 있다면 true
		if (ExistingItem->quantity >= ItemRecipe->ingredients[i].quantity)
		{
			UE_LOG(LogTemp, Warning, TEXT("You have amount of quantity! you can craft!!"));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("You dont have amount of quantity, so you cant craft"));
			return false;
		}
	}

	// -결과 아이템의 수량이 수용할 수 있는지 체크- 
	if (!ItemRecipe->item) return false;
	auto ResultItem = FindItem(ItemRecipe->item);
	// 결과 아이템의 수량을 확인하기 위한 변수
	int32 CurrentResultQuantity = 0;
	// 아이템이 존재하면 n의 값, 존재하지 않으면 0의 값으로 처리
	if (ResultItem)
	{
		CurrentResultQuantity = ResultItem->quantity;
	}
	// *현재 아이템의 수량*과 *결과 아이템의 수량*의 합이, 결과 아이템의 *최대 수량*보다 많다면 false 처리
	if (CurrentResultQuantity + ItemRecipe->ResultQuantity > ItemRecipe->item->MaxStack)
	{
		return false;
	}

	return true;
}