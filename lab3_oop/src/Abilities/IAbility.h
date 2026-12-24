#pragma once

#include "AbilityContext.h"
#include "AbilityType.h"

#include <string>

class Robot;
class GameField;

class IAbility
{

public:
	virtual ~IAbility() = default;

	virtual AbilityType getType() const = 0;

	virtual bool use(
		Robot& user,
		GameField& field,
		const AbilityContext& context
	) = 0;

	virtual bool canUse(
		Robot& user,
		GameField& field,
		const AbilityContext& context
	) const = 0;

	virtual int getEnergyCost() const = 0;

	virtual std::string getName() const = 0;

	virtual bool needsTarget() const = 0;

	virtual void upgrade() = 0;
	virtual int getUpgradeLevel() const = 0;
};
