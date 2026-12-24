#include "AreaAttackAbility.h"

#include "../Robot.h"
#include "../GameField.h"
#include "../Constants.h"
#include "../Statuses/OverloadStatus.h"

AreaAttackAbility::AreaAttackAbility()
{
	radius = AREA_ATTACK_RADIUS;
	upgradeLevel = 0;
}

AbilityType AreaAttackAbility::getType() const
{
	return AbilityType::AreaAttack;
}

bool AreaAttackAbility::use(
	Robot& user,
	GameField& field,
	const AbilityContext& context
)
{
	auto robots = field.getRobotsInRange(
		user.getX(),
		user.getY(),
		radius
	);

	bool attacked = false;

	for (Robot* robot : robots)
	{
		if (robot == &user)
		{
			continue;
		}

		field.attack(user, *robot, user.getAttack());

		if (robot->isAlive())
		{
			robot->addStatus(std::make_unique<OverloadStatus>());
		}

		attacked = true;
	}

	return attacked;
}

bool AreaAttackAbility::canUse(
	Robot& user,
	GameField& field,
	const AbilityContext& context
) const
{
	auto robots = field.getRobotsInRange(
		user.getX(),
		user.getY(),
		radius
	);

	for (Robot* robot : robots)
	{
		if (robot != &user)
		{
			return true;
		}
	}

	return false;
}

int AreaAttackAbility::getEnergyCost() const
{
	return AREA_ATTACK_ENERGY_COST;
}

std::string AreaAttackAbility::getName() const
{
	return "Area Attack";
}

bool AreaAttackAbility::needsTarget() const
{
	return false;
}

void AreaAttackAbility::upgrade()
{
	radius += AREA_ATTACK_RADIUS_UPGRADE;
	upgradeLevel++;
}

int AreaAttackAbility::getUpgradeLevel() const
{
	return upgradeLevel;
}
