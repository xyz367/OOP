#include "RangedAttackAbility.h"

#include "../Robot.h"
#include "../GameField.h"
#include "../Constants.h"
#include "../Statuses/BurnStatus.h"

RangedAttackAbility::RangedAttackAbility()
{
	damage = RANGED_ATTACK_DAMAGE;
	upgradeLevel = 0;
}

AbilityType RangedAttackAbility::getType() const
{
	return AbilityType::RangedAttack;
}

bool RangedAttackAbility::use(
	Robot& user,
	GameField& field,
	const AbilityContext& context
)
{
	Cell* cell = field.getCell(
		context.targetX,
		context.targetY
	);

	if (cell == nullptr || !cell->hasRobot())
		return false;

	Robot* target = cell->getRobot();

	field.attack(user, *target, damage);

	target->addStatus(std::make_unique<BurnStatus>(BURN_DURATION, BURN_DAMAGE));

	return true;
}

bool RangedAttackAbility::canUse(
	Robot& user,
	GameField& field,
	const AbilityContext& context
) const
{
	int distance =
		std::abs(user.getX() - context.targetX)
		+
		std::abs(user.getY() - context.targetY);

	if (distance > RANGED_ATTACK_MAX_DISTANCE)
		return false;

	Cell* cell = field.getCell(
		context.targetX,
		context.targetY
	);

	if (cell == nullptr)
		return false;

	if (!cell->hasRobot())
		return false;

	Robot* target = cell->getRobot();

	if (target == &user)
		return false;

	return true;
}

int RangedAttackAbility::getEnergyCost() const
{
	return RANGED_ATTACK_ENERGY_COST;
}

std::string RangedAttackAbility::getName() const
{
	return "Ranged Attack";
}

bool RangedAttackAbility::needsTarget() const
{
	return true;
}

void RangedAttackAbility::upgrade()
{
	damage += RANGED_ATTACK_DAMAGE_UPGRADE;
	upgradeLevel++;
}

int RangedAttackAbility::getUpgradeLevel() const
{
	return upgradeLevel;
}
