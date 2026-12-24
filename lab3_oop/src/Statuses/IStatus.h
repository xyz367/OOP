#pragma once

#include <string>

#include "StatusType.h"

class Robot;

class IStatus
{

public:
	virtual ~IStatus() = default;

	virtual StatusType getType() const = 0;
	virtual std::string getName() const = 0;
	virtual std::string getDescription() const = 0;

	virtual void onTurnStart(Robot& robot) = 0;
	virtual void onTurnEnd(Robot& robot) = 0;
	virtual void onReceiveDamage(Robot& robot, int& damage) = 0;
	virtual bool onUseAbility(Robot& robot) = 0;
	virtual bool onMove(Robot& robot) = 0;

	virtual bool isExpired() const = 0;

	virtual void merge(const IStatus& other) = 0;
};
