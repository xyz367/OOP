#pragma once

#include <vector>
#include <memory>
#include <random>

#include "Statuses/IStatus.h"
#include "Robot.h"

class Cell
{
	friend class SaveSystem;

private:
	bool passable;
	int difficulty;

	bool discovered;

	Robot* robot;

	std::vector<std::unique_ptr<IStatus>> statuses;

public:
	Cell(bool passable = true, int difficulty = 1);

	bool isPassable() const;

	int getDifficulty() const;
	Robot* getRobot() const;

	bool hasRobot() const;

	bool isDiscovered() const;

	bool hasStatuses() const;

	std::string getStatusSymbol() const;

	void discover();

	void placeRobot(Robot* newRobot);
	Robot* removeRobot();

	void addStatus(std::unique_ptr<IStatus> status);

	std::unique_ptr<IStatus> takeRandomStatus(std::mt19937& generator);
};
