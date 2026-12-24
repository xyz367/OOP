#include "SlowStatus.h"

SlowStatus::SlowStatus(int turns)
{
	duration = turns;
}

StatusType SlowStatus::getType() const
{
	return StatusType::Slow;
}

std::string SlowStatus::getName() const
{
	return "Slow";
}

std::string SlowStatus::getDescription() const
{
	return "Slow (" +
		std::to_string(duration) +
		")";
}

void SlowStatus::onTurnStart(Robot&)
{
}

void SlowStatus::onTurnEnd(Robot&)
{
	duration--;
}

void SlowStatus::onReceiveDamage(Robot&, int&)
{
}

bool SlowStatus::onUseAbility(Robot&)
{
	return true;
}

bool SlowStatus::onMove(Robot&)
{
	return false;
}

bool SlowStatus::isExpired() const
{
	return duration <= 0;
}

void SlowStatus::merge(const IStatus&)
{
	duration++;
}
