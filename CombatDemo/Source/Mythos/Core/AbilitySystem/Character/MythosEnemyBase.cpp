// Copyright Epic Games, Inc. All Rights Reserved.

#include "MythosEnemyBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Core/AbilitySystem/Component/MythosAbilitySystemComponent.h"
#include "Core/AbilitySystem/Component/MythosAttributeSet.h"

void AMythosEnemyBase::UpdateMaxWalkSpeed(float NewMaxWalkSpeed)
{
	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = NewMaxWalkSpeed;
	}
}

void AMythosEnemyBase::ModifyEnemyHealth(float DeltaHealth)
{
	// Attribute writes should be server-authoritative.
	if (!HasAuthority())
	{
		return;
	}

	UMythosAttributeSet* AS = GetAttributeSet();
	if (!AS)
	{
		return;
	}

	const float TargetHealth = AS->GetHealth() + DeltaHealth;
	const float ClampedHealth = FMath::Clamp(TargetHealth, 0.0f, AS->GetMaxHealth());
	AS->SetHealth(ClampedHealth);
}

void AMythosEnemyBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// Enemy-only default health
	if (HasAuthority())
	{
		if (UMythosAttributeSet* AS = GetAttributeSet())
		{
			AS->SetMaxHealth(800.0f);
			AS->SetHealth(800.0f);
		}
	}
}

void AMythosEnemyBase::InitializeCharacterTypeTags()
{
	if (AbilitySystemComponent)
	{
		// Add Enemy tag instead of Player tag
		FGameplayTag EnemyTag = FGameplayTag::RequestGameplayTag(TEXT("CharacterType.Enemy"));
		AbilitySystemComponent->AddLooseGameplayTag(EnemyTag);
	}
}

