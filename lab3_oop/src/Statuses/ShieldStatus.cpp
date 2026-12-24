#include "ShieldStatus.h"
#include "../Constants.h"

ShieldStatus::ShieldStatus(int value)
{
	shield = value;
}

StatusType ShieldStatus::getType() const
{
	return StatusType::Shield;
}

std::string ShieldStatus::getName() const
{
	return "Shield";
}

std::string ShieldStatus::getDescription() const
{
	return "Shield (" +
		std::to_string(shield) +
		")";
}

void ShieldStatus::onTurnStart(Robot&)
{
}

void ShieldStatus::onTurnEnd(Robot&)
{
}

bool ShieldStatus::onMove(Robot&)
{
	return true;
}

bool ShieldStatus::onUseAbility(Robot&)
{
	return true;
}

void ShieldStatus::onReceiveDamage(Robot&, int& damage)
{
	if (damage <= shield)
	{
		shield -= damage;
		damage = 0;
	}
	else
	{
		damage -= shield;
		shield = 0;
	}
}

bool ShieldStatus::isExpired() const
{
	return shield <= 0;
}

void ShieldStatus::merge(const IStatus& other)
{
	const auto& shield =
		static_cast<const ShieldStatus&>(other);

	this->shield += shield.shield;
}
