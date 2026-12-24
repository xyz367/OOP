#include "HealAbility.h"

#include "../Robot.h"
#include "../Constants.h"
#include "../Statuses/ShieldStatus.h"

HealAbility::HealAbility()
{
	healAmount = HEAL_AMOUNT;
	upgradeLevel = 0;
}

AbilityType HealAbility::getType() const
{
	return AbilityType::Heal;
}

bool HealAbility::use(
	Robot& user,
	GameField& field,
	const AbilityContext& context
)
{
	int missingHealth = user.getMaxHealth() - user.getHealth();
	int overheal = healAmount - missingHealth;

	user.heal(healAmount);

	if (overheal > 0)
	{
		user.addStatus(std::make_unique<ShieldStatus>(overheal));
	}

	return true;
}

bool HealAbility::canUse(
	Robot& user,
	GameField& field,
	const AbilityContext& context
) const
{
	return true;
}

int HealAbility::getEnergyCost() const
{
	return HEAL_ENERGY_COST;
}

std::string HealAbility::getName() const
{
	return "Heal";
}

bool HealAbility::needsTarget() const
{
	return false;
}

void HealAbility::upgrade()
{
	healAmount += HEAL_UPGRADE_AMOUNT;
	upgradeLevel++;
}

int HealAbility::getUpgradeLevel() const
{
	return upgradeLevel;
}
