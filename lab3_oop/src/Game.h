#pragma once

#include <algorithm>
#include <cstdlib>
#include <memory>
#include <random>
#include <utility>

#include "Abilities/HealAbility.h"
#include "Abilities/AreaAttackAbility.h"
#include "Abilities/RangedAttackAbility.h"
#include "Abilities/TeleportAbility.h"
#include "Command.h"
#include "GameState.h"
#include "Level.h"

template <class Generator>
class Game
{
	friend class SaveSystem;

private:
	Generator generator;
	std::unique_ptr<Level> level;
	int currentLevel = 1;
	GameState state = GameState::Playing;
	bool turnStarted = false;
	std::mt19937 randomGenerator;
	Robot player;

public:
	explicit Game(Generator generator, bool createLevel = true);

	void update();

	GameState getState() const;

	const GameField& getField() const;

	const Robot& getPlayer() const;

	MoveResult movePlayer(Command command);

	AbilityResult usePlayerAbility(int index, const AbilityContext& context);

	void endPlayerTurn();

	void addPlayerAbility(AbilityType type);

	bool upgradePlayerAbility(int index);

	bool consumeLevelUp();

private:
	bool loadLevel();

	bool isLevelComplete() const;

	bool isAdjacent(const Robot& first, const Robot& second) const;

	bool moveEnemy(Robot& enemy);

	void updateVisibility();

	void enemyTurn();

	void giveEnemyAbility(Robot& enemy);

	void tryEnemyAbility(Robot& enemy);
};

template <class Generator>
Game<Generator>::Game(Generator generator, bool createLevel)
	: generator(std::move(generator)),
	  randomGenerator(std::random_device{}()), player(false)
{
	if (createLevel)
		loadLevel();
}

template <class Generator>
void Game<Generator>::update()
{
	if (state != GameState::Playing)
		return;

	if (!player.isAlive())
	{
		state = GameState::Lost;
		return;
	}

	while (isLevelComplete())
	{
		if (!generator.hasNextLevel(currentLevel))
		{
			state = GameState::Won;
			return;
		}

		++currentLevel;

		if (!loadLevel())
			return;

		turnStarted = false;
	}

	if (!turnStarted)
	{
		player.startTurn();
		turnStarted = true;

		if (!player.isAlive())
			state = GameState::Lost;
	}
}

template <class Generator>
GameState Game<Generator>::getState() const
{
	return state;
}

template <class Generator>
const GameField& Game<Generator>::getField() const
{
	return level->getField();
}

template <class Generator>
const Robot& Game<Generator>::getPlayer() const
{
	return player;
}

template <class Generator>
MoveResult Game<Generator>::movePlayer(Command command)
{
	if (state != GameState::Playing || !turnStarted || !player.isAlive() || isLevelComplete())
		return MoveResult::Blocked;

	int dx = 0;
	int dy = 0;

	switch (command)
	{
	case Command::MoveUp:
		dy = -1;
		break;

	case Command::MoveDown:
		dy = 1;
		break;

	case Command::MoveLeft:
		dx = -1;
		break;

	case Command::MoveRight:
		dx = 1;
		break;

	default:
		return MoveResult::Blocked;
	}

	MoveResult result = level->getField().moveRobot(
		&player, player.getX() + dx, player.getY() + dy);

	if (result == MoveResult::Moved)
		updateVisibility();

	return result;
}

template <class Generator>
AbilityResult Game<Generator>::usePlayerAbility(int index, const AbilityContext& context)
{
	if (state != GameState::Playing || !turnStarted || !player.isAlive() || isLevelComplete())
		return AbilityResult::Failed;

	AbilityResult result = player.useAbility(index, level->getField(), context);

	if (result == AbilityResult::Success)
		updateVisibility();

	return result;
}

template <class Generator>
void Game<Generator>::endPlayerTurn()
{
	if (state != GameState::Playing || !turnStarted || !player.isAlive() || isLevelComplete())
		return;

	player.endTurn();

	if (player.isAlive())
		enemyTurn();

	turnStarted = false;
}

template <class Generator>
void Game<Generator>::addPlayerAbility(AbilityType type)
{
	if (player.hasAbility(type))
		return;

	switch (type)
	{
	case AbilityType::Heal:
		player.addAbility(std::make_unique<HealAbility>());
		break;

	case AbilityType::AreaAttack:
		player.addAbility(std::make_unique<AreaAttackAbility>());
		break;

	case AbilityType::RangedAttack:
		player.addAbility(std::make_unique<RangedAttackAbility>());
		break;

	case AbilityType::Teleport:
		player.addAbility(std::make_unique<TeleportAbility>());
		break;
	}
}

template <class Generator>
bool Game<Generator>::upgradePlayerAbility(int index)
{
	IAbility* ability = player.getAbility(index);
	return ability && player.upgradeAbility(ability->getType());
}

template <class Generator>
bool Game<Generator>::consumeLevelUp()
{
	return player.consumeLevelUp();
}

template <class Generator>
bool Game<Generator>::loadLevel()
{
	level = generator.generate(currentLevel, player);

	if (!level)
	{
		state = GameState::LevelError;
		return false;
	}

	player.clearStatuses();
	player.resetEnergy();
	player.resetSpeed();

	for (Robot& enemy : level->getEnemies())
	{
		giveEnemyAbility(enemy);
	}

	updateVisibility();
	return true;
}

template <class Generator>
bool Game<Generator>::isAdjacent(const Robot& first, const Robot& second) const
{
	int dx = std::abs(first.getX() - second.getX());

	int dy = std::abs(first.getY() - second.getY());

	return dx + dy == 1;
}

template <class Generator>
bool Game<Generator>::moveEnemy(Robot& enemy)
{
	struct Direction
	{
		int dx;
		int dy;
	};

	Direction directions[4] =
	{
		{ 0, -1 },
		{ 0, 1 },
		{ -1, 0 },
		{ 1, 0 }
	};

	std::shuffle(
		std::begin(directions),
		std::end(directions),
		randomGenerator
	);

	for (const Direction& direction : directions)
	{
		MoveResult result = level->getField().moveRobot(
			&enemy,
			enemy.getX() + direction.dx,
			enemy.getY() + direction.dy
		);

		if (result == MoveResult::Moved ||
			result == MoveResult::Interacted)
		{
			return true;
		}
	}

	return false;
}

template <class Generator>
void Game<Generator>::updateVisibility()
{
	int px = player.getX();

	int py = player.getY();

	int range = player.getVisionRange();

	for (int y = py - range; y <= py + range; y++)
	{
		for (int x = px - range; x <= px + range; x++)
		{
			Cell* cell = level->getField().getCell(x, y);

			if (cell != nullptr)
			{
				cell->discover();
			}
		}
	}
}

template <class Generator>
void Game<Generator>::enemyTurn()
{
	for (Robot& enemy : level->getEnemies())
	{
		if (!player.isAlive())
			break;

		if (!enemy.isAlive())
			continue;

		enemy.startTurn();

		if (!enemy.isAlive())
		{
			level->getField().removeRobot(enemy.getX(), enemy.getY());
			continue;
		}

		tryEnemyAbility(enemy);

		while (enemy.getSpeed() > 0 && player.isAlive())
		{
			if (isAdjacent(enemy, player))
			{
				MoveResult result = level->getField().moveRobot(
					&enemy,
					player.getX(),
					player.getY()
				);

				if (result != MoveResult::Interacted)
					break;
			}
			else
			{
				if (!moveEnemy(enemy))
				{
					break;
				}
			}
		}

		enemy.endTurn();

		if (!enemy.isAlive())
			level->getField().removeRobot(enemy.getX(), enemy.getY());
	}
}

template <class Generator>
void Game<Generator>::giveEnemyAbility(Robot& enemy)
{
	std::uniform_int_distribution<int> distribution(0, 1);

	if (distribution(randomGenerator) == 0)
	{
		enemy.addAbility(
			std::make_unique<HealAbility>()
		);
	}
	else
	{
		enemy.addAbility(
			std::make_unique<TeleportAbility>()
		);
	}
}

template <class Generator>
void Game<Generator>::tryEnemyAbility(Robot& enemy)
{
	IAbility* ability = enemy.getAbility(0);

	if (ability == nullptr)
		return;

	AbilityContext context;

	if (ability->needsTarget())
	{
		context.targetX = randomGenerator() % level->getField().getWidth();
		context.targetY = randomGenerator() % level->getField().getHeight();
	}

	enemy.useAbility(0, level->getField(), context);
}

template <class Generator>
bool Game<Generator>::isLevelComplete() const
{
	for (const Robot& enemy : level->getEnemies())
	{
		if (enemy.isAlive())
			return false;
	}

	return true;
}
