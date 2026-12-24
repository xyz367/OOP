#include "Cell.h"
#include <random>

Cell::Cell(bool passable, int difficulty)
{
	this->passable = passable;
	this->difficulty = difficulty;
	discovered = false;
	robot = nullptr;
}

bool Cell::isPassable() const
{
	return passable;
}

int Cell::getDifficulty() const
{
	return difficulty;
}

Robot* Cell::getRobot() const
{
	return robot;
}

bool Cell::hasRobot() const
{
	return robot != nullptr;
}

bool Cell::isDiscovered() const
{
	return discovered;
}

void Cell::discover()
{
	discovered = true;
}

void Cell::placeRobot(Robot* newRobot)
{
	robot = newRobot;
}

Robot* Cell::removeRobot()
{
	Robot* removedRobot = robot;
	robot = nullptr;

	return removedRobot;
}

void Cell::addStatus(std::unique_ptr<IStatus> status)
{
	statuses.push_back(std::move(status));
}

bool Cell::hasStatuses() const
{
	return !statuses.empty();
}

std::string Cell::getStatusSymbol() const
{
	std::string result;

	for (const auto& status : statuses)
	{
		switch (status->getType())
		{
		case StatusType::Slow:
			result += "S";
			break;

		case StatusType::Burn:
			result += "B";
			break;

		case StatusType::Shield:
			result += "H";
			break;

		case StatusType::Overload:
			result += "O";
			break;
		}
	}

	return result;
}

std::unique_ptr<IStatus> Cell::takeRandomStatus(
	std::mt19937& generator
)
{
	if (statuses.empty())
	{
		return nullptr;
	}

	std::uniform_int_distribution<int> distribution(
		0,
		static_cast<int>(statuses.size()) - 1
	);

	int index = distribution(generator);

	auto status = std::move(statuses[index]);

	statuses.erase(
		statuses.begin() + index
	);

	return status;
}
