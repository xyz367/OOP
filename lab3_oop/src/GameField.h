#pragma once

#include <random>
#include <vector>
#include <memory>

#include "Cell.h"
#include "Moveresult.h"
#include "Statuses/IStatus.h"

class GameField
{
	friend class SaveSystem;

private:
	int width;
	int height;

	Cell** cells;

	std::mt19937 randomGenerator;

public:
	GameField(int width, int height, int difficulty = 1, bool randomField = true);

	int getWidth() const;

	int getHeight() const;

	bool isInside(int x, int y) const;
	Cell* getCell(int x, int y) const;

	std::vector<Robot*> getRobotsInRange(int x, int y, int range) const;

	bool canPlaceRobot(int x, int y) const;

	bool placeRobot(Robot* robot, int x, int y);

	bool removeRobot(int x, int y);

	MoveResult moveRobot(Robot* robot, int newX, int newY);

	void attack(Robot& attacker, Robot& defender, int damage);

	bool placeRobotRandomly(Robot* robot);

	bool teleportRobot(Robot* robot, int newX, int newY);

	~GameField();

private:
	void generateField(int difficulty);

	void generateCellStatuses(Cell& cell, int difficulty);

	std::unique_ptr<IStatus> createRandomStatus();
};
