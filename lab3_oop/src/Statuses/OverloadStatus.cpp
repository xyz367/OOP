#include "OverloadStatus.h"

OverloadStatus::OverloadStatus()
{
	expired = false;
}

StatusType OverloadStatus::getType() const
{
	return StatusType::Overload;
}

std::string OverloadStatus::getName() const
{
	return "Overload";
}

std::string OverloadStatus::getDescription() const
{
	return "Overload";
}

void OverloadStatus::onTurnStart(Robot&)
{
}

void OverloadStatus::onTurnEnd(Robot&)
{
}

void OverloadStatus::onReceiveDamage(Robot&, int&)
{
}

bool OverloadStatus::onUseAbility(Robot&)
{
	expired = true;
	return false;
}

bool OverloadStatus::onMove(Robot&)
{
	return true;
}

bool OverloadStatus::isExpired() const
{
	return expired;
}

void OverloadStatus::merge(const IStatus&)
{
}
