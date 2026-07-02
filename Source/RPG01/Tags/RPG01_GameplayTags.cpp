// Copyright (c) 2026, Jan-Niklas Keck

#include "Tags/RPG01_GameplayTags.h"

namespace RPG01
{
	UE_DEFINE_GAMEPLAY_TAG(Invalid, "RPG01.Invalid");

	namespace ABILITY
	{
		UE_DEFINE_GAMEPLAY_TAG(Action, "RPG01.Ability.Action");
	}

	namespace EVENT
	{
		UE_DEFINE_GAMEPLAY_TAG(Encounter_Start, "RPG01.Event.Encounter.Start");
		UE_DEFINE_GAMEPLAY_TAG(Encounter_End, "RPG01.Event.Encounter.End");
		UE_DEFINE_GAMEPLAY_TAG(Encounter_Turn_Start, "RPG01.Event.Encounter.Turn.Start");
		UE_DEFINE_GAMEPLAY_TAG(Encounter_Turn_End, "RPG01.Event.Encounter.Turn.End");
		UE_DEFINE_GAMEPLAY_TAG(Encounter_Character_Added, "RPG01.Event.Encounter.Character.Added");
		UE_DEFINE_GAMEPLAY_TAG(Encounter_Character_Removed, "RPG01.Event.Encounter.Character.Removed");

		UE_DEFINE_GAMEPLAY_TAG(Ability_ActionSelector, "RPG01.Event.Ability.ActionSelector");

		UE_DEFINE_GAMEPLAY_TAG(Ability_Stride, "RPG01.Event.Ability.Stride");
		UE_DEFINE_GAMEPLAY_TAG(Ability_Stride_Group, "RPG01.Event.Ability.Stride.Group");
		UE_DEFINE_GAMEPLAY_TAG(Ability_Stride_Interact, "RPG01.Event.Ability.Stride.Interact");

		UE_DEFINE_GAMEPLAY_TAG(Ability_Strike_MainHand, "RPG01.Event.Ability.Strike.MainHand");
		UE_DEFINE_GAMEPLAY_TAG(Ability_Strike_OffHand, "RPG01.Event.Ability.Strike.OffHand");

		UE_DEFINE_GAMEPLAY_TAG(HitReaction, "RPG01.Event.HitReaction");

		UE_DEFINE_GAMEPLAY_TAG(Death, "RPG01.Event.Death");
		UE_DEFINE_GAMEPLAY_TAG(Dying, "RPG01.Event.Dying");
		UE_DEFINE_GAMEPLAY_TAG(Revive, "RPG01.Event.Revive");
	}

	namespace DAMAGE_TYPE
	{
		UE_DEFINE_GAMEPLAY_TAG(Slashing, "RPG01.Damage.Type.Slashing");
		UE_DEFINE_GAMEPLAY_TAG(Piercing, "RPG01.Damage.Type.Piercing");
		UE_DEFINE_GAMEPLAY_TAG(Bludgeoning, "RPG01.Damage.Type.Bludgeoning");

		UE_DEFINE_GAMEPLAY_TAG(Fire, "RPG01.Damage.Type.Fire");
		UE_DEFINE_GAMEPLAY_TAG(Cold, "RPG01.Damage.Type.Cold");
	}

	namespace EFFECT
	{
		UE_DEFINE_GAMEPLAY_TAG(Magnitude, "RPG01.Effect.Magnitude");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Damage, "RPG01.Effect.Magnitude.Damage");

		UE_DEFINE_GAMEPLAY_TAG(Magnitude_ArmorClass, "RPG01.Effect.Magnitude.ArmorClass");

		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Acrobatics, "RPG01.Effect.Magnitude.Acrobatics");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Arcana, "RPG01.Effect.Magnitude.Arcana");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Athletics, "RPG01.Effect.Magnitude.Athletics");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Crafting, "RPG01.Effect.Magnitude.Crafting");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Deception, "RPG01.Effect.Magnitude.Deception");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Diplomacy, "RPG01.Effect.Magnitude.Diplomacy");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Intimidation, "RPG01.Effect.Magnitude.Intimidation");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Medicine, "RPG01.Effect.Magnitude.Medicine");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Nature, "RPG01.Effect.Magnitude.Nature");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Occultism, "RPG01.Effect.Magnitude.Occultism");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Perception, "RPG01.Effect.Magnitude.Perception");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Performance, "RPG01.Effect.Magnitude.Performance");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Religion, "RPG01.Effect.Magnitude.Religion");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Society, "RPG01.Effect.Magnitude.Society");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Stealth, "RPG01.Effect.Magnitude.Stealth");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Survival, "RPG01.Effect.Magnitude.Survival");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Thievery, "RPG01.Effect.Magnitude.Thievery");

		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Fortitude, "RPG01.Effect.Magnitude.Fortitude");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Reflex, "RPG01.Effect.Magnitude.Reflex");
		UE_DEFINE_GAMEPLAY_TAG(Magnitude_Will, "RPG01.Effect.Magnitude.Will");
	}

	namespace ATTRIBUTE
	{
		UE_DEFINE_GAMEPLAY_TAG(Strength, "RPG01.Attribute.Strength");
		UE_DEFINE_GAMEPLAY_TAG(Dexterity, "RPG01.Attribute.Dexterity");
		UE_DEFINE_GAMEPLAY_TAG(Constitution, "RPG01.Attribute.Constitution");
		UE_DEFINE_GAMEPLAY_TAG(Intelligence, "RPG01.Attribute.Intelligence");
		UE_DEFINE_GAMEPLAY_TAG(Wisdom, "RPG01.Attribute.Wisdom");
		UE_DEFINE_GAMEPLAY_TAG(Charisma, "RPG01.Attribute.Charisma");
	}

	namespace SKILL
	{
		UE_DEFINE_GAMEPLAY_TAG(Acrobatics, "RPG01.Skill.Acrobatics");
		UE_DEFINE_GAMEPLAY_TAG(Arcana, "RPG01.Skill.Arcana");
		UE_DEFINE_GAMEPLAY_TAG(Athletics, "RPG01.Skill.Athletics");
		UE_DEFINE_GAMEPLAY_TAG(Crafting, "RPG01.Skill.Crafting");
		UE_DEFINE_GAMEPLAY_TAG(Deception, "RPG01.Skill.Deception");
		UE_DEFINE_GAMEPLAY_TAG(Diplomacy, "RPG01.Skill.Diplomacy");
		UE_DEFINE_GAMEPLAY_TAG(Intimidation, "RPG01.Skill.Intimidation");
		UE_DEFINE_GAMEPLAY_TAG(Medicine, "RPG01.Skill.Medicine");
		UE_DEFINE_GAMEPLAY_TAG(Nature, "RPG01.Skill.Nature");
		UE_DEFINE_GAMEPLAY_TAG(Occultism, "RPG01.Skill.Occultism");
		UE_DEFINE_GAMEPLAY_TAG(Perception, "RPG01.Skill.Perception");
		UE_DEFINE_GAMEPLAY_TAG(Performance, "RPG01.Skill.Performance");
		UE_DEFINE_GAMEPLAY_TAG(Religion, "RPG01.Skill.Religion");
		UE_DEFINE_GAMEPLAY_TAG(Society, "RPG01.Skill.Society");
		UE_DEFINE_GAMEPLAY_TAG(Stealth, "RPG01.Skill.Stealth");
		UE_DEFINE_GAMEPLAY_TAG(Survival, "RPG01.Skill.Survival");
		UE_DEFINE_GAMEPLAY_TAG(Thievery, "RPG01.Skill.Thievery");
	}

	namespace STATE
	{
		UE_DEFINE_GAMEPLAY_TAG(Ability_Action_Active, "RPG01.State.Ability.Action.Active");
	}

	namespace SAVINGTHROW
	{
		UE_DEFINE_GAMEPLAY_TAG(Fortitude, "RPG01.SavingThrow.Fortitude");
		UE_DEFINE_GAMEPLAY_TAG(Reflex, "RPG01.SavingThrow.Reflex");
		UE_DEFINE_GAMEPLAY_TAG(Will, "RPG01.SavingThrow.Will");
	}

	namespace PROFICIENCY
	{
		UE_DEFINE_GAMEPLAY_TAG(Rank_Untrained, "RPG01.Proficiency.Rank.Untrained");
		UE_DEFINE_GAMEPLAY_TAG(Rank_Trained, "RPG01.Proficiency.Rank.Trained");
		UE_DEFINE_GAMEPLAY_TAG(Rank_Expert, "RPG01.Proficiency.Rank.Expert");
		UE_DEFINE_GAMEPLAY_TAG(Rank_Master, "RPG01.Proficiency.Rank.Master");
		UE_DEFINE_GAMEPLAY_TAG(Rank_Legendary, "RPG01.Proficiency.Rank.Legendary");

		UE_DEFINE_GAMEPLAY_TAG(Weapon_Simple, "RPG01.Proficiency.Weapon.Simple");
		UE_DEFINE_GAMEPLAY_TAG(Weapon_Martial, "RPG01.Proficiency.Weapon.Martial");
		UE_DEFINE_GAMEPLAY_TAG(Weapon_Advanced, "RPG01.Proficiency.Weapon.Advanced");
		UE_DEFINE_GAMEPLAY_TAG(Weapon_Unarmed, "RPG01.Proficiency.Weapon.Unarmed");

		UE_DEFINE_GAMEPLAY_TAG(SpellAttack, "RPG01.Proficiency.SpellAttack");

		UE_DEFINE_GAMEPLAY_TAG(Armor_Light, "RPG01.Proficiency.Armor.Light");
		UE_DEFINE_GAMEPLAY_TAG(Armor_Medium, "RPG01.Proficiency.Armor.Medium");
		UE_DEFINE_GAMEPLAY_TAG(Armor_Heavy, "RPG01.Proficiency.Armor.Heavy");
		UE_DEFINE_GAMEPLAY_TAG(Armor_Unarmored, "RPG01.Proficiency.Armor.Unarmored");
	}

	namespace ITEM
	{
		namespace SLOT
		{
			UE_DEFINE_GAMEPLAY_TAG(MainHand, "RPG01.Item.Slot.MainHand");
			UE_DEFINE_GAMEPLAY_TAG(OffHand, "RPG01.Item.Slot.OffHand");
			UE_DEFINE_GAMEPLAY_TAG(Armor, "RPG01.Item.Slot.Armor");
		}

		namespace TYPE
		{
			UE_DEFINE_GAMEPLAY_TAG(Armor, "RPG01.Item.Type.Armor");
			UE_DEFINE_GAMEPLAY_TAG(Shield, "RPG01.Item.Type.Shield");
			UE_DEFINE_GAMEPLAY_TAG(Weapon, "RPG01.Item.Type.Weapon");
		}
	}

	namespace WEAPON_TRAIT
	{
		UE_DEFINE_GAMEPLAY_TAG(Agile, "RPG01.Trait.Weapon.Agile");
		UE_DEFINE_GAMEPLAY_TAG(Finesse, "RPG01.Trait.Weapon.Finesse");
	}
}