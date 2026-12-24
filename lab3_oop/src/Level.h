#pragma once

#include <vector>

#include "GameField.h"
#include "Robot.h"

class Level
{

private:
	GameField field;
	std::vector<Robot> enemies;

public:
	Level(int width, int height, int enemyCount, int difficulty = 1, bool randomField = true);

	bool placeRobots(Robot& player);

	GameField& getField();

	const GameField& getField() const;

	std::vector<Robot>& getEnemies();

	const std::vector<Robot>& getEnemies() const;
};
