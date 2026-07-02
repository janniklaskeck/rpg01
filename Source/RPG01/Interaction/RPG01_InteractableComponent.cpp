// Copyright (c) 2026, Jan-Niklas Keck

#include "Interaction/RPG01_InteractableComponent.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "GenericTeamAgentInterface.h"
#include "Character/RPG01_CharacterTypes.h"

URPG01_InteractableComponent::URPG01_InteractableComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void URPG01_InteractableComponent::BeginPlay()
{
	Super::BeginPlay();

	HighlightMaterialInstance = UKismetMaterialLibrary::CreateDynamicMaterialInstance(this, OutlineMaterial, NAME_None, EMIDCreationFlags::Transient);
	check(HighlightMaterialInstance);
}

void URPG01_InteractableComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void URPG01_InteractableComponent::SetHighlightMeshComponent(UMeshComponent* MeshComponent)
{
	HighlightMeshComponent = MeshComponent;
	ensure(HighlightMeshComponent);
}

void URPG01_InteractableComponent::SetHighlightEnabled(const bool bEnabled)
{
	bHighlightEnabled = bEnabled;

	UpdateState();
}

void URPG01_InteractableComponent::SetSelectionEnabled(const bool bEnabled)
{
	bIsSelected = bEnabled;

	UpdateState();
}

bool URPG01_InteractableComponent::IsActorSelected() const
{
	return bIsSelected;
}

bool URPG01_InteractableComponent::IsActorHighlighted() const
{
	return bHighlightEnabled;
}

void URPG01_InteractableComponent::UpdateState()
{
	const bool bNeedOutline = bIsSelected || bHighlightEnabled;

	if (bNeedOutline)
	{
		HighlightMeshComponent->SetOverlayMaterial(HighlightMaterialInstance);
	}
	else
	{
		HighlightMeshComponent->SetOverlayMaterial(nullptr);
		return;
	}

	HighlightMaterialInstance->SetScalarParameterValue("SelectionPulseSpeed", bIsSelected * SelectionPulseSpeedMultiplier);

	const IGenericTeamAgentInterface* OwnerTeamAgent = Cast<const IGenericTeamAgentInterface>(GetOwner());
	if (!OwnerTeamAgent)
	{
		return;
	}

	const ETeamAttitude::Type Attitude = FGenericTeamId::GetAttitude(OwnerTeamAgent->GetGenericTeamId(), FGenericTeamId((uint8)ERPG01_Faction::PlayerGroup));

	FLinearColor OutlineColor = FLinearColor::Black;

	switch (Attitude)
	{
	case ETeamAttitude::Friendly:
		OutlineColor = FLinearColor::Green;
		break;
	case ETeamAttitude::Neutral:
		OutlineColor = FLinearColor::Yellow;
		break;
	case ETeamAttitude::Hostile:
		OutlineColor = FLinearColor::Red;
		break;
	}

	HighlightMaterialInstance->SetVectorParameterValue("Color", OutlineColor);
}
