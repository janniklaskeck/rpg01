// Copyright (c), 2026, Jan-Niklas Keck

#include "RPG01_AIController.h"

#include "Character/RPG01_Character_Base.h"
#include "RPG01_AIBehaviorComponent.h"
#include "Core/RPG01_EncounterComponent.h"
#include "Util/RPG01_GameplayStatics.h"
#include "Core/RPG01_CharacterManagerComponent.h"
#include "Core/RPG01_GameInstance.h"

#include "Perception/AIPerceptionComponent.h"

ARPG01_AIController::ARPG01_AIController()
{
	BehaviorComponent = CreateDefaultSubobject<URPG01_AIBehaviorComponent>(TEXT("BehaviorComponent"));

	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>("PerceptionComponent");

	PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ARPG01_AIController::OnActorPerceived);
	PerceptionComponent->OnTargetPerceptionForgotten.AddDynamic(this, &ARPG01_AIController::OnActorForgotten);
}

void ARPG01_AIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	ControlledCharacter = Cast<ARPG01_Character_Base>(InPawn);
}

void ARPG01_AIController::SetBehaviorProfile(URPG01_AIBehavior_ProfileDataAsset* NewAIBehaviorProfile)
{
	BehaviorComponent->SetAIBehaviorProfile(NewAIBehaviorProfile);
}

const TArray<ARPG01_Character_Base*> ARPG01_AIController::GetPerceivedCharacters() const
{
	return PerceivedCharacters;
}

void ARPG01_AIController::OnActorPerceived(AActor* Actor, FAIStimulus Stimulus)
{
	if (ARPG01_Character_Base* PerceivedCharacter = Cast<ARPG01_Character_Base>(Actor))
	{
		PerceivedCharacters.Add(PerceivedCharacter);

		URPG01_EncounterComponent* EncounterComponent = URPG01_GameplayStatics::GetEncounterComponent(this);

		// If we perceive a character already in an encounter just add ourselves to it
		if (EncounterComponent->IsEncounterActive() && EncounterComponent->GetEncounterCharacters().Contains(PerceivedCharacter))
		{
			EncounterComponent->AddCharacter(ControlledCharacter);
		}
		else
		{
			if (FGenericTeamId::GetAttitude(Actor, ControlledCharacter) == ETeamAttitude::Hostile)
			{
				EncounterComponent->StartEncounter({ PerceivedCharacter, ControlledCharacter });
			}
		}
	}
}

void ARPG01_AIController::OnActorForgotten(AActor* Actor)
{
	if (ARPG01_Character_Base* ForgottenCharacter = Cast<ARPG01_Character_Base>(Actor))
	{
		PerceivedCharacters.Remove(ForgottenCharacter);
	}
}
