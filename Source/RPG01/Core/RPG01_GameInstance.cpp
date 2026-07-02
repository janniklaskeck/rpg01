// Copyright (c) 2026, Jan-Niklas Keck


#include "Core/RPG01_GameInstance.h"

#include "Character/RPG01_CharacterTypes.h"

#include "GenericTeamAgentInterface.h"

void URPG01_GameInstance::Init()
{
	Super::Init();

	auto AttitudeSolver = [](FGenericTeamId FirstTeam, FGenericTeamId SecondTeam)
		{
			const ERPG01_Faction FirstFaction = static_cast<ERPG01_Faction>(FirstTeam.GetId());
			const ERPG01_Faction SecondFaction = static_cast<ERPG01_Faction>(SecondTeam.GetId());

			if (FirstFaction == SecondFaction)
			{
				return ETeamAttitude::Friendly;
			}

			return ETeamAttitude::Type::Hostile;
		};

	FGenericTeamId::SetAttitudeSolver(AttitudeSolver);
}
