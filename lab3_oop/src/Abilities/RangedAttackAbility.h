#pragma once

#include "IAbility.h"

class RangedAttackAbility : public IAbility
{

private:
	int damage;
	int upgradeLevel;

public:
	RangedAttackAbility();

	AbilityType getType() const override;

	bool canUse(
		Robot& user,
		GameField& field,
		const AbilityContext& context
	) const override;

	bool use(
		Robot& user,
		GameField& field,
		const AbilityContext& context
	) override;

	int getEnergyCost() const override;

	std::string getName() const override;

	bool needsTarget() const override;

	void upgrade() override;

	int getUpgradeLevel() const override;
};
