#include "Level.h"

#include <algorithm>

Level::Level(int width, int height, int enemyCount, int difficulty, bool randomField)
	: field(width, height, difficulty, randomField)
{
	if (enemyCount <= 0)
		return;

	int availableCells = 0;

	for (int y = 0; y < field.getHeight(); ++y)
	{
		for (int x = 0; x < field.getWidth(); ++x)
		{
			if (x == 0 && y == 0)
				continue;

			if (field.canPlaceRobot(x, y))
				++availableCells;
		}
	}

	enemyCount = std::min(enemyCount, availableCells);
	enemies.reserve(enemyCount);

	for (int i = 0; i < enemyCount; ++i)
	{
		enemies.emplace_back(true);
	}
}

bool Level::placeRobots(Robot& player)
{
	if (!field.placeRobot(&player, 0, 0))
		return false;

	for (Robot& enemy : enemies)
	{
		if (!field.placeRobotRandomly(&enemy))
			return false;
	}

	return true;
}

GameField& Level::getField()
{
	return field;
}

std::vector<Robot>& Level::getEnemies()
{
	return enemies;
}

const std::vector<Robot>& Level::getEnemies() const
{
	return enemies;
}

const GameField& Level::getField() const
{
	return field;
}
