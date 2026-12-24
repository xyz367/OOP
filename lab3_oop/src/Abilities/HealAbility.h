#pragma once

#include "IAbility.h"

class HealAbility : public IAbility
{

private:
	int healAmount;
	int upgradeLevel;

public:
	HealAbility();

	AbilityType getType() const override;

	bool use(
		Robot& user,
		GameField& field,
		const AbilityContext& context
	) override;

	bool canUse(
		Robot& user,
		GameField& field,
		const AbilityContext& context
	) const override;

	int getEnergyCost() const override;

	std::string getName() const override;

	bool needsTarget() const override;

	void upgrade() override;

	int getUpgradeLevel() const override;
};
