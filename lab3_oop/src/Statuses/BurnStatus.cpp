#include "BurnStatus.h"
#include "../Robot.h"
#include "../Constants.h"

BurnStatus::BurnStatus(int turns, int damage)
{
	duration = turns;
	damagePerTurn = damage;
}

StatusType BurnStatus::getType() const
{
	return StatusType::Burn;
}

std::string BurnStatus::getName() const
{
	return "Burn";
}

std::string BurnStatus::getDescription() const
{
	return "Burn (" +
		std::to_string(duration) +
		")";
}

void BurnStatus::onTurnStart(Robot&)
{
}

void BurnStatus::onTurnEnd(Robot& robot)
{
	robot.receiveDamage(damagePerTurn);
	duration--;
}

void BurnStatus::onReceiveDamage(Robot&, int&)
{
}

bool BurnStatus::onUseAbility(Robot&)
{
	return true;
}

bool BurnStatus::onMove(Robot&)
{
	return true;
}

bool BurnStatus::isExpired() const
{
	return duration <= 0;
}

void BurnStatus::merge(const IStatus& other)
{
	const auto& burn =
		static_cast<const BurnStatus&>(other);

	duration += burn.duration;
}
