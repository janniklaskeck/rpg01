// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/RPG01_GameplayAbility_Death.h"

#include "Character/RPG01_Character_Base.h"
#include "Tags/RPG01_GameplayTags.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "../Core/RPG01_EncounterComponent.h"
#include "../Util/RPG01_GameplayStatics.h"
#include "../Character/Data/RPG01_CharacterData_Animations.h"

URPG01_GameplayAbility_Death::URPG01_GameplayAbility_Death()
{
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	TriggerData.TriggerTag = RPG01::EVENT::Death;

	AbilityTriggers.Add(TriggerData);
}

bool URPG01_GameplayAbility_Death::CanActivateAbility(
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

void URPG01_GameplayAbility_Death::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	PlayDeathMontage();

	URPG01_EncounterComponent* EncounterComponent = URPG01_GameplayStatics::GetEncounterComponent(this);

	EncounterComponent->RemoveCharacter(GetOwnerCharacter());
}

void URPG01_GameplayAbility_Death::EndAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	bool bReplicateEndAbility, 
	bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

UAnimMontage* URPG01_GameplayAbility_Death::GetDeathMontage() const
{
	ARPG01_Character_Base* OwnerCharacter = GetOwnerCharacter();
	URPG01_CharacterData_Animations* CharacterAnimations = OwnerCharacter->GetCharacterAnimations();

	if (!CharacterAnimations || CharacterAnimations->DeathMontages.IsEmpty())
	{
		return nullptr;
	}

	const int32 RandomIndex = FMath::RandRange(0, CharacterAnimations->DeathMontages.Num() - 1);
	return CharacterAnimations->DeathMontages[RandomIndex];
}

void URPG01_GameplayAbility_Death::PlayDeathMontage()
{
	UAnimMontage* Montage = GetDeathMontage();
	ensure(Montage);

	MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, "URPG01_GameplayAbility_Death_PlayDeathMontage", Montage, 1.f);
	MontageTask->OnCompleted.AddDynamic(this, &URPG01_GameplayAbility_Death::OnMontageCompleted);
	MontageTask->OnBlendOut.AddDynamic(this, &URPG01_GameplayAbility_Death::OnMontageCompleted);
	MontageTask->OnInterrupted.AddDynamic(this, &URPG01_GameplayAbility_Death::OnMontageCompleted);

	MontageTask->ReadyForActivation();
}

void URPG01_GameplayAbility_Death::OnMontageCompleted()
{
	K2_EndAbility();
}
