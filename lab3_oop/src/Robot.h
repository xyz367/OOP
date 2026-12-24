#pragma once

#include <vector>
#include <memory>

#include "Abilities/AbilityResult.h"
#include "Abilities/IAbility.h"
#include "Statuses/IStatus.h"

class GameField;

class Robot
{
	friend class SaveSystem;

private:
	int health;
	int maxHealth;

	int attack;

	int energy;
	int maxEnergy;

	int experience;
	int experienceToNextLevel;

	int speed;
	int maxSpeed;

	int visionRange;

	int level;

	bool enemy;

	std::vector<std::unique_ptr<IAbility>> abilities;
	std::vector<std::unique_ptr<IStatus>> statuses;

	int x;
	int y;

	int pendingLevelUps;

public:
	Robot(bool isEnemy);
	~Robot() = default;

	Robot(const Robot&) = delete;
	Robot& operator=(const Robot&) = delete;

	Robot(Robot&&) noexcept = default;
	Robot& operator=(Robot&&) noexcept = default;

	int getHealth() const;

	int getMaxHealth() const;

	int getAttack() const;

	int getEnergy() const;

	int getMaxEnergy() const;

	int getExperience() const;

	int getExperienceToNextLevel() const;

	int getSpeed() const;

	int getMaxSpeed() const;

	int getVisionRange() const;

	int getLevel() const;

	bool isEnemy() const;

	int getX() const;

	int getY() const;

	bool isAlive() const;

	int getAbilityCount() const;

	bool hasAbility(AbilityType type) const;

	const std::vector<std::unique_ptr<IStatus>>& getStatuses() const;

	void receiveDamage(int damage);

	void heal(int amount);

	bool trySpendEnergy(int amount);

	void resetEnergy();

	void gainExperience(int amount);

	void setStartingLevel(int startingLevel);

	bool trySpendSpeed(int amount);

	void resetSpeed();

	void setPosition(int x, int y);

	void addAbility(std::unique_ptr<IAbility> ability);

	AbilityResult useAbility(int index, GameField& field, const AbilityContext& context);
	IAbility* getAbility(int index);

	const IAbility* getAbility(int index) const;

	bool consumeLevelUp();

	bool upgradeAbility(AbilityType type);

	void addStatus(std::unique_ptr<IStatus> status);

	void clearStatuses();

	void startTurn();

	void endTurn();

	bool canMove();

	bool canUseAbilities();

private:
	void levelUp();

	void removeExpiredStatuses();
};
