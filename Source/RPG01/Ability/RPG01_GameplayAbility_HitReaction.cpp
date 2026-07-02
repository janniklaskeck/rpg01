// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/RPG01_GameplayAbility_HitReaction.h"

#include "Character/RPG01_Character_Base.h"
#include "Tags/RPG01_GameplayTags.h"
#include "Util/RPG01_GameplayStatics.h"
#include "Character/Data/RPG01_CharacterData_Animations.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

URPG01_GameplayAbility_HitReaction::URPG01_GameplayAbility_HitReaction()
{
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	TriggerData.TriggerTag = RPG01::EVENT::HitReaction;

	AbilityTriggers.Add(TriggerData);
}

bool URPG01_GameplayAbility_HitReaction::CanActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayTagContainer* SourceTags, 
	const FGameplayTagContainer* TargetTags, 
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	if (IsValid(MontageTask))
	{
		return !MontageTask->IsActive();
	}

	return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

void URPG01_GameplayAbility_HitReaction::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	PlayMontage();
}

void URPG01_GameplayAbility_HitReaction::EndAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	bool bReplicateEndAbility, 
	bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

UAnimMontage* URPG01_GameplayAbility_HitReaction::GetMontage() const
{
	ARPG01_Character_Base* OwnerCharacter = GetOwnerCharacter();
	URPG01_CharacterData_Animations* CharacterAnimations = OwnerCharacter->GetCharacterAnimations();

	if (!CharacterAnimations || CharacterAnimations->HitReactionMontages.IsEmpty())
	{
		return nullptr;
	}

	const int32 RandomIndex = FMath::RandRange(0, CharacterAnimations->HitReactionMontages.Num() - 1);
	return CharacterAnimations->HitReactionMontages[RandomIndex];
}

void URPG01_GameplayAbility_HitReaction::PlayMontage()
{
	UAnimMontage* Montage = GetMontage();
	ensure(Montage);

	MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, "URPG01_GameplayAbility_HitReaction::PlayMontage", Montage, 1.f);
	MontageTask->OnCompleted.AddDynamic(this, &URPG01_GameplayAbility_HitReaction::OnMontageCompleted);
	MontageTask->OnBlendOut.AddDynamic(this, &URPG01_GameplayAbility_HitReaction::OnMontageCompleted);
	MontageTask->OnInterrupted.AddDynamic(this, &URPG01_GameplayAbility_HitReaction::OnMontageCompleted);

	MontageTask->ReadyForActivation();
}

void URPG01_GameplayAbility_HitReaction::OnMontageCompleted()
{
	K2_EndAbility();
}
