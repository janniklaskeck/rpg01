// Copyright (c) 2026, Jan-Niklas Keck


#include "Character/RPG01_CharacterAttributeSet.h"

#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"
#include "RPG01_Character_Base.h"

void URPG01_CharacterAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, HP, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, MaxHP, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, TempHP, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, HeroPoints, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Actions, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Reactions, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, ArmorClass, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Speed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, RemainingMovement, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Strength, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Dexterity, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Constitution, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Intelligence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Wisdom, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Charisma, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Acrobatics, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Arcana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Athletics, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Crafting, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Deception, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Diplomacy, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Intimidation, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Medicine, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Nature, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Occultism, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Perception, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Performance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Religion, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Society, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Stealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Survival, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Thievery, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Fortitude, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Reflex, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Will, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, Initiative, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPG01_CharacterAttributeSet, ClassDC, COND_None, REPNOTIFY_Always);
}

void URPG01_CharacterAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetMaxHPAttribute())
	{
		const int32 OldMaxHP = FMath::RoundHalfFromZero(GetMaxHP());
		const int32 NewMaxHP = FMath::RoundHalfFromZero(FMath::Max(NewValue, 1.f)); // Max hp should never go below 1
		const int32 Delta = NewMaxHP - OldMaxHP;

		UAbilitySystemComponent* ASC = GetOwningAbilitySystemComponent();
		ASC->ApplyModToAttributeUnsafe(GetHPAttribute(), EGameplayModOp::Additive, Delta);
	}
	else if (Attribute == GetTempHPAttribute())
	{
		// only replace temp hp if newer value is larger
		const float CurrentTempHP = TempHP.GetCurrentValue();
		NewValue = FMath::Max(0.f, NewValue);
		if (NewValue < CurrentTempHP)
		{
			NewValue = CurrentTempHP;
		}
	}
	else if (Attribute == GetHeroPointsAttribute())
	{
		constexpr float MaxHeroPoints = 3.f;
		NewValue = FMath::RoundHalfFromZero(FMath::Clamp(NewValue, 0.f, MaxHeroPoints));
	}
	else if (Attribute == GetActionsAttribute() ||
		Attribute == GetReactionsAttribute() ||
		Attribute == GetSpeedAttribute() ||
		Attribute == GetRemainingMovementAttribute())
	{
		NewValue = FMath::RoundHalfFromZero(FMath::Max(NewValue, 0.f));
	}
}

void URPG01_CharacterAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	FGameplayEffectContextHandle Context = Data.EffectSpec.GetContext();
	UAbilitySystemComponent* Source = Context.GetOriginalInstigatorAbilitySystemComponent();
	const FGameplayTagContainer& SourceTags = *Data.EffectSpec.CapturedSourceTags.GetAggregatedTags();
	FGameplayTagContainer SpecAssetTags;
	Data.EffectSpec.GetAllAssetTags(SpecAssetTags);

	// Get the Target actor, which should be our owner
	AActor* TargetActor = nullptr;
	AController* TargetController = nullptr;
	ARPG01_Character_Base* TargetCharacter = nullptr;
	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		TargetActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
		TargetController = Data.Target.AbilityActorInfo->PlayerController.Get();
		TargetCharacter = Cast<ARPG01_Character_Base>(TargetActor);
	}

	// Get the Source actor
	AActor* SourceActor = nullptr;
	AController* SourceController = nullptr;
	ARPG01_Character_Base* SourceCharacter = nullptr;
	if (Source && Source->AbilityActorInfo.IsValid() && Source->AbilityActorInfo->AvatarActor.IsValid())
	{
		SourceActor = Source->AbilityActorInfo->AvatarActor.Get();
		SourceController = Source->AbilityActorInfo->PlayerController.Get();
		if (SourceController == nullptr && SourceActor != nullptr)
		{
			if (APawn* Pawn = Cast<APawn>(SourceActor))
			{
				SourceController = Pawn->GetController();
			}
		}

		// Use the controller to find the source pawn
		if (SourceController)
		{
			SourceCharacter = Cast<ARPG01_Character_Base>(SourceController->GetPawn());
		}
		else
		{
			SourceCharacter = Cast<ARPG01_Character_Base>(SourceActor);
		}

		// Set the causer actor based on context if it's set
		if (Context.GetEffectCauser())
		{
			SourceActor = Context.GetEffectCauser();
		}
	}

	if (Data.EvaluatedData.Attribute == GetHPAttribute())
	{
		SetHP(FMath::RoundHalfFromZero(FMath::Clamp(GetHP(), 0.f, GetMaxHP())));
	}
	else if (Data.EvaluatedData.Attribute == GetDamageAttribute())
	{
		// Apply damage and react to damage being done
		// Different damage types are handled in the GE execution calculation

		// Try to extract a hit result
		FHitResult HitResult;
		if (Context.GetHitResult())
		{
			HitResult = *Context.GetHitResult();
		}

		// Store a local copy of the amount of damage done and clear the damage attribute
		const float LocalDamageDone = GetDamage();
		SetDamage(0.f);

		if (LocalDamageDone > 0.0f)
		{
			// If character was alive before damage is added, handle damage
			// This prevents damage being added to dead things and replaying death animations
			const bool bWasAlive = GetHP() > 0.f;

			if (!ensure(bWasAlive))
			{
			}

			// Apply the health change and then clamp it
			const float NewHealth = GetHP() - LocalDamageDone;
			SetHP(FMath::RoundHalfFromZero(FMath::Clamp(NewHealth, 0.0f, GetMaxHP())));

			if (TargetCharacter && bWasAlive)
			{
				// TODO Fire events for feedback
			}
		}
	}
}

void URPG01_CharacterAttributeSet::OnRep_HP(const FGameplayAttributeData& OldHP)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, HP, OldHP);
}

void URPG01_CharacterAttributeSet::OnRep_MaxHP(const FGameplayAttributeData& OldMaxHP)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, MaxHP, OldMaxHP);
}

void URPG01_CharacterAttributeSet::OnRep_TempHP(const FGameplayAttributeData& OldTempHP)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, TempHP, OldTempHP);
}

void URPG01_CharacterAttributeSet::OnRep_HeroPoints(const FGameplayAttributeData& OldHeroPoints)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, HeroPoints, OldHeroPoints);
}

//////////////////////////////////////////////////////////////////////////

void URPG01_CharacterAttributeSet::OnRep_Actions(const FGameplayAttributeData& OldAction)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Actions, OldAction);
}

void URPG01_CharacterAttributeSet::OnRep_Reactions(const FGameplayAttributeData& OldReactions)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Reactions, OldReactions);
}

//////////////////////////////////////////////////////////////////////////

void URPG01_CharacterAttributeSet::OnRep_ArmorClass(const FGameplayAttributeData& OldArmorClass)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, ArmorClass, OldArmorClass);
}

//////////////////////////////////////////////////////////////////////////

void URPG01_CharacterAttributeSet::OnRep_Speed(const FGameplayAttributeData& OldSpeed)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Speed, OldSpeed);
}

void URPG01_CharacterAttributeSet::OnRep_RemainingMovement(const FGameplayAttributeData& OldRemainingMovement)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, RemainingMovement, OldRemainingMovement);
}

//////////////////////////////////////////////////////////////////////////

void URPG01_CharacterAttributeSet::OnRep_Strength(const FGameplayAttributeData& OldStrength)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Strength, OldStrength);
}

void URPG01_CharacterAttributeSet::OnRep_Dexterity(const FGameplayAttributeData& OldDexterity)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Dexterity, OldDexterity);
}

void URPG01_CharacterAttributeSet::OnRep_Constitution(const FGameplayAttributeData& OldConstitution)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Constitution, OldConstitution);
}

void URPG01_CharacterAttributeSet::OnRep_Intelligence(const FGameplayAttributeData& OldIntelligence)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Intelligence, OldIntelligence);
}

void URPG01_CharacterAttributeSet::OnRep_Wisdom(const FGameplayAttributeData& OldWisdom)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Wisdom, OldWisdom);
}

void URPG01_CharacterAttributeSet::OnRep_Charisma(const FGameplayAttributeData& OldCharisma)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Charisma, OldCharisma);
}

//////////////////////////////////////////////////////////////////////////

void URPG01_CharacterAttributeSet::OnRep_Acrobatics(const FGameplayAttributeData& OldAcrobatics)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Acrobatics, OldAcrobatics);
}

void URPG01_CharacterAttributeSet::OnRep_Arcana(const FGameplayAttributeData& OldArcana)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Arcana, OldArcana);
}

void URPG01_CharacterAttributeSet::OnRep_Athletics(const FGameplayAttributeData& OldAthletics)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Athletics, OldAthletics);
}

void URPG01_CharacterAttributeSet::OnRep_Crafting(const FGameplayAttributeData& OldCrafting)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Crafting, OldCrafting);
}

void URPG01_CharacterAttributeSet::OnRep_Deception(const FGameplayAttributeData& OldDeception)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Deception, OldDeception);
}

void URPG01_CharacterAttributeSet::OnRep_Diplomacy(const FGameplayAttributeData& OldDiplomacy)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Diplomacy, OldDiplomacy);
}

void URPG01_CharacterAttributeSet::OnRep_Intimidation(const FGameplayAttributeData& OldIntimidation)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Intimidation, OldIntimidation);
}

void URPG01_CharacterAttributeSet::OnRep_Medicine(const FGameplayAttributeData& OldMedicine)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Medicine, OldMedicine);
}

void URPG01_CharacterAttributeSet::OnRep_Nature(const FGameplayAttributeData& OldNature)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Nature, OldNature);
}

void URPG01_CharacterAttributeSet::OnRep_Occultism(const FGameplayAttributeData& OldOccultism)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Occultism, OldOccultism);
}

void URPG01_CharacterAttributeSet::OnRep_Perception(const FGameplayAttributeData& OldPerception)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Perception, OldPerception);
}

void URPG01_CharacterAttributeSet::OnRep_Performance(const FGameplayAttributeData& OldPerformance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Performance, OldPerformance);
}

void URPG01_CharacterAttributeSet::OnRep_Religion(const FGameplayAttributeData& OldReligion)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Religion, OldReligion);
}

void URPG01_CharacterAttributeSet::OnRep_Society(const FGameplayAttributeData& OldSociety)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Society, OldSociety);
}

void URPG01_CharacterAttributeSet::OnRep_Stealth(const FGameplayAttributeData& OldStealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Stealth, OldStealth);
}

void URPG01_CharacterAttributeSet::OnRep_Survival(const FGameplayAttributeData& OldSurvival)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Survival, OldSurvival);
}

void URPG01_CharacterAttributeSet::OnRep_Thievery(const FGameplayAttributeData& OldThievery)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Thievery, OldThievery);
}

//////////////////////////////////////////////////////////////////////////

void URPG01_CharacterAttributeSet::OnRep_Fortitude(const FGameplayAttributeData& OldFortitude)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Fortitude, OldFortitude);
}

void URPG01_CharacterAttributeSet::OnRep_Reflex(const FGameplayAttributeData& OldReflex)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Reflex, OldReflex);
}

void URPG01_CharacterAttributeSet::OnRep_Will(const FGameplayAttributeData& OldWill)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Will, OldWill);
}

//////////////////////////////////////////////////////////////////////////

void URPG01_CharacterAttributeSet::OnRep_Initiative(const FGameplayAttributeData& OldInitiative)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, Initiative, OldInitiative);
}

void URPG01_CharacterAttributeSet::OnRep_ClassDC(const FGameplayAttributeData& OldClassDC)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPG01_CharacterAttributeSet, ClassDC, OldClassDC);
}
