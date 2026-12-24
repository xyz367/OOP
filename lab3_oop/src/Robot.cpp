#include <utility>
#include <algorithm>

#include "Robot.h"
#include "Constants.h"
#include "Abilities/IAbility.h"

Robot::Robot(bool isEnemy)
{
	maxHealth = DEFAULT_HEALTH;
	health = DEFAULT_HEALTH;

	attack = DEFAULT_ATTACK;

	maxEnergy = DEFAULT_ENERGY;
	energy = DEFAULT_ENERGY;

	maxSpeed = DEFAULT_SPEED;
	speed = DEFAULT_SPEED;

	visionRange = DEFAULT_VISION;

	experience = DEFAULT_EXPERIENCE;
	experienceToNextLevel = EXPERIENCE_TO_NEXT_LEVEL;

	level = DEFAULT_LEVEL;

	enemy = isEnemy;

	x = -1;
	y = -1;

	pendingLevelUps = 0;
}

int Robot::getHealth() const
{
	return health;
}

int Robot::getMaxHealth() const
{
	return maxHealth;
}

int Robot::getAttack() const
{
	return attack;
}

int Robot::getEnergy() const
{
	return energy;
}

int Robot::getMaxEnergy() const
{
	return maxEnergy;
}

int Robot::getExperience() const
{
	return experience;
}

int Robot::getExperienceToNextLevel() const
{
	return experienceToNextLevel;
}

int Robot::getSpeed() const
{
	return speed;
}

int Robot::getMaxSpeed() const
{
	return maxSpeed;
}

int Robot::getVisionRange() const
{
	return visionRange;
}

int Robot::getLevel() const
{
	return level;
}

bool Robot::isEnemy() const
{
	return enemy;
}

int Robot::getX() const
{
	return x;
}

int Robot::getY() const
{
	return y;
}

bool Robot::isAlive() const
{
	return health > 0;
}

int Robot::getAbilityCount() const
{
	return abilities.size();
}

bool Robot::hasAbility(AbilityType type) const
{
	for (const auto& ability : abilities)
	{
		if (ability->getType() == type)
		{
			return true;
		}
	}

	return false;
}

const std::vector<std::unique_ptr<IStatus>>& Robot::getStatuses() const
{
	return statuses;
}

void Robot::receiveDamage(int damage)
{
	if (damage < 0)
	{
		damage = 0;
	}

	for (auto& status : statuses)
	{
		status->onReceiveDamage(*this, damage);
	}

	health = (health - damage > 0) ? health - damage : 0;
}

void Robot::heal(int amount)
{
	if (amount <= 0)
		return;

	health = (amount + health <= maxHealth) ? amount + health : maxHealth;
}

bool Robot::trySpendEnergy(int amount)
{
	if (amount < 0 || energy < amount)
		return false;

	energy -= amount;
	return true;
}

void Robot::resetEnergy()
{
	energy = maxEnergy;
}

void Robot::gainExperience(int amount)
{
	if (amount <= 0)
		return;

	experience += amount;

	while (experience >= experienceToNextLevel)
	{
		experience -= experienceToNextLevel;
		levelUp();
	}
}

void Robot::setStartingLevel(int startingLevel)
{
	while (level < startingLevel)
		levelUp();

	pendingLevelUps = 0;
}

bool Robot::trySpendSpeed(int amount)
{
	if (amount < 0 || speed < amount)
		return false;

	speed -= amount;
	return true;
}

void Robot::resetSpeed()
{
	speed = maxSpeed;
}

void Robot::setPosition(int x, int y)
{
	this->x = x;
	this->y = y;
}

void Robot::addAbility(std::unique_ptr<IAbility> ability)
{
	abilities.push_back(std::move(ability));
}

AbilityResult Robot::useAbility(
	int index,
	GameField& field,
	const AbilityContext& context
)
{
	if (index < 0 || index >= abilities.size())
	{
		return AbilityResult::InvalidIndex;
	}

	IAbility* ability = abilities[index].get();

	if (!canUseAbilities())
	{
		return AbilityResult::Overloaded;
	}

	if (!ability->canUse(*this, field, context))
	{
		return AbilityResult::Failed;
	}

	if (!trySpendEnergy(ability->getEnergyCost()))
	{
		return AbilityResult::NotEnoughEnergy;
	}

	ability->use(*this, field, context);

	return AbilityResult::Success;
}

IAbility* Robot::getAbility(int index)
{
	if (index < 0 ||
		index >= static_cast<int>(abilities.size()))
	{
		return nullptr;
	}

	return abilities[index].get();
}

bool Robot::consumeLevelUp()
{
	if (pendingLevelUps == 0)
	{
		return false;
	}

	pendingLevelUps--;
	return true;
}

bool Robot::upgradeAbility(AbilityType type)
{
	for (auto& ability : abilities)
	{
		if (ability->getType() == type)
		{
			ability->upgrade();
			return true;
		}
	}

	return false;
}

void Robot::addStatus(std::unique_ptr<IStatus> status)
{
	for (auto& existing : statuses)
	{
		if (existing->getType() == status->getType())
		{
			existing->merge(*status);
			return;
		}
	}

	statuses.push_back(std::move(status));
}

void Robot::clearStatuses()
{
	statuses.clear();
}

void Robot::startTurn()
{
	resetSpeed();
	resetEnergy();

	for (auto& status : statuses)
	{
		status->onTurnStart(*this);
	}

	removeExpiredStatuses();
}

void Robot::endTurn()
{
	for (auto& status : statuses)
	{
		status->onTurnEnd(*this);
	}

	removeExpiredStatuses();
}

bool Robot::canMove()
{
	for (auto& status : statuses)
	{
		if (!status->onMove(*this))
		{
			return false;
		}
	}

	return true;
}

bool Robot::canUseAbilities()
{
	bool canUse = true;

	for (auto& status : statuses)
	{
		if (!status->onUseAbility(*this))
		{
			canUse = false;
		}
	}

	removeExpiredStatuses();

	return canUse;
}

void Robot::levelUp()
{
	level++;

	maxHealth += HEALTH_PER_LEVEL;
	health = maxHealth;

	attack += ATTACK_PER_LEVEL;

	maxEnergy += ENERGY_PER_LEVEL;
	energy = maxEnergy;

	maxSpeed += SPEED_PER_LEVEL;
	speed = maxSpeed;

	experienceToNextLevel += EXPERIENCE_STEP;

	pendingLevelUps++;
}

void Robot::removeExpiredStatuses()
{
	statuses.erase(
		std::remove_if(
			statuses.begin(),
			statuses.end(),
			[](const auto& status)
			{
				return status->isExpired();
			}
		),
		statuses.end()
	);
}

const IAbility* Robot::getAbility(int index) const
{
	if (index < 0 || index >= static_cast<int>(abilities.size()))
		return nullptr;

	return abilities[index].get();
}
