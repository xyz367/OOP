#include "TeleportAbility.h"

#include "../Robot.h"
#include "../GameField.h"
#include "../Constants.h"

#include <cstdlib>

TeleportAbility::TeleportAbility()
{
	energyCost = TELEPORT_ENERGY_COST;
	upgradeLevel = 0;
}

AbilityType TeleportAbility::getType() const
{
	return AbilityType::Teleport;
}

bool TeleportAbility::use(
	Robot& user,
	GameField& field,
	const AbilityContext& context
)
{
	return field.teleportRobot(
		&user,
		context.targetX,
		context.targetY
	);
}

bool TeleportAbility::canUse(
	Robot& user,
	GameField& field,
	const AbilityContext& context
) const
{
	int distance =
		std::abs(user.getX() - context.targetX) +
		std::abs(user.getY() - context.targetY);

	if (distance > TELEPORT_MAX_DISTANCE)
	{
		return false;
	}

	return field.canPlaceRobot(
		context.targetX,
		context.targetY
	);
}

int TeleportAbility::getEnergyCost() const
{
	return energyCost;
}

std::string TeleportAbility::getName() const
{
	return "Teleport";
}

bool TeleportAbility::needsTarget() const
{
	return true;
}

void TeleportAbility::upgrade()
{
	if (energyCost > TELEPORT_MIN_ENERGY_COST)
	{
		energyCost -= TELEPORT_ENERGY_REDUCTION;
		upgradeLevel++;
	}
}

int TeleportAbility::getUpgradeLevel() const
{
	return upgradeLevel;
}
