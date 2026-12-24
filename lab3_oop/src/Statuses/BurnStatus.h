#pragma once

#include "IStatus.h"

class BurnStatus : public IStatus
{
	friend class SaveSystem;

private:
	int duration;
	int damagePerTurn;

public:
	BurnStatus(
		int turns,
		int damage = 5
	);

	StatusType getType() const override;

	std::string getName() const override;

	std::string getDescription() const override;

	void onTurnStart(Robot& robot) override;

	void onTurnEnd(Robot& robot) override;

	void onReceiveDamage(Robot& robot, int& damage) override;

	bool onUseAbility(Robot& robot) override;

	bool onMove(Robot& robot) override;

	bool isExpired() const override;

	void merge(const IStatus& other) override;
};
