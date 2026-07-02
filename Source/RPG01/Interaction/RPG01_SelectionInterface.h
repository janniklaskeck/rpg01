// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "RPG01_SelectionInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class URPG01_SelectionInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class RPG01_API IRPG01_SelectionInterface
{
	GENERATED_BODY()

public:

	virtual void SetActorHighlighted(const bool bIsSelected) = 0;

	virtual bool IsActorHighlighted() const = 0;

	virtual void SetActorSelected(const bool bIsSelected) = 0;

	virtual bool IsActorSelected() const = 0;
};
