#include "GameField.h"
#include "Constants.h"

#include <algorithm>
#include <utility>

#include "Statuses/SlowStatus.h"
#include "Statuses/BurnStatus.h"
#include "Statuses/ShieldStatus.h"
#include "Statuses/OverloadStatus.h"

GameField::GameField(int width, int height, int difficulty, bool randomField)
	: randomGenerator(std::random_device{}())
{
	if (width < MIN_FIELD_SIZE)
		width = MIN_FIELD_SIZE;

	if (width > MAX_FIELD_SIZE)
		width = MAX_FIELD_SIZE;

	if (height < MIN_FIELD_SIZE)
		height = MIN_FIELD_SIZE;

	if (height > MAX_FIELD_SIZE)
		height = MAX_FIELD_SIZE;

	this->width = width;
	this->height = height;

	cells = new Cell*[height];

	for (int i = 0; i < height; i++)
	{
		cells[i] = new Cell[width];
	}

	if (randomField)
		generateField(difficulty);
}

int GameField::getWidth() const
{
	return width;
}

int GameField::getHeight() const
{
	return height;
}

bool GameField::isInside(int x, int y) const
{
	if (x < 0 || x >= width)
		return false;

	if (y < 0 || y >= height)
		return false;

	return true;
}

Cell* GameField::getCell(int x, int y) const
{
	if (!isInside(x, y))
		return nullptr;

	return &cells[y][x];
}

std::vector<Robot*> GameField::getRobotsInRange(
	int x,
	int y,
	int range
) const
{
	std::vector<Robot*> robots;

	for (int row = y - range; row <= y + range; row++)
	{
		for (int col = x - range; col <= x + range; col++)
		{
			if (std::abs(col - x) + std::abs(row - y) > range)
			{
				continue;
			}

			Cell* cell = getCell(col, row);

			if (cell == nullptr)
			{
				continue;
			}

			if (!cell->hasRobot())
			{
				continue;
			}

			robots.push_back(cell->getRobot());
		}
	}

	return robots;
}

bool GameField::canPlaceRobot(int x, int y) const
{
	Cell* cell = getCell(x, y);

	if (cell == nullptr)
		return false;

	if (!cell->isPassable())
		return false;

	if (cell->hasRobot())
		return false;

	return true;
}

bool GameField::placeRobot(Robot* robot, int x, int y)
{
	if (!canPlaceRobot(x, y))
		return false;

	getCell(x, y)->placeRobot(robot);
	robot->setPosition(x, y);
	return true;
}

bool GameField::removeRobot(int x, int y)
{
	if (!isInside(x, y))
		return false;

	Cell* cell = getCell(x, y);

	if (!cell->hasRobot())
		return false;

	Robot* robot = cell->removeRobot();

	robot->setPosition(-1, -1);
	return true;
}

MoveResult GameField::moveRobot(Robot* robot, int newX, int newY)
{
	if (!isInside(newX, newY))
		return MoveResult::InvalidPosition;

	if (!robot->canMove())
		return MoveResult::Blocked;

	Cell* newCell = getCell(newX, newY);

	if (!newCell->isPassable())
		return MoveResult::Blocked;

	if (newCell->hasRobot())
	{
		Robot& other = *newCell->getRobot();

		if (!robot->trySpendEnergy(INTERACTION_ENERGY_COST))
			return MoveResult::NotEnoughEnergy;

		attack(*robot, other, robot->getAttack());

		return MoveResult::Interacted;
	}

	int oldX = robot->getX();
	int oldY = robot->getY();

	Cell* oldCell = getCell(oldX, oldY);

	if (oldCell == nullptr)
		return MoveResult::InvalidPosition;

	int speedCost = newCell->getDifficulty();

	if (!robot->trySpendSpeed(speedCost))
		return MoveResult::NotEnoughSpeed;

	oldCell->removeRobot();
	newCell->placeRobot(robot);

	robot->setPosition(newX, newY);

	if (newCell->hasStatuses())
	{
		robot->addStatus(newCell->takeRandomStatus(randomGenerator));
	}

	return MoveResult::Moved;
}

void GameField::attack(Robot& attacker, Robot& defender, int damage)
{
	if (attacker.isEnemy() == defender.isEnemy())
	{
		defender.heal(damage);
	}
	else
	{
		defender.receiveDamage(damage);
	}

	attacker.gainExperience(EXPERIENCE_FOR_INTERACTION);

	if (!defender.isAlive())
	{
		removeRobot(defender.getX(), defender.getY());

		attacker.gainExperience(EXPERIENCE_FOR_KILL);
	}
}

bool GameField::placeRobotRandomly(Robot* robot)
{
	std::vector<std::pair<int, int>> positions;

	positions.reserve(width * height);

	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			positions.emplace_back(x, y);
		}
	}

	std::shuffle(
		positions.begin(),
		positions.end(),
		randomGenerator
	);

	for (const auto& [x, y] : positions)
	{
		if (placeRobot(robot, x, y))
			return true;
	}

	return false;
}

bool GameField::teleportRobot(
	Robot* robot,
	int newX,
	int newY
)
{
	if (!canPlaceRobot(newX, newY))
		return false;

	int oldX = robot->getX();
	int oldY = robot->getY();

	Cell* oldCell = getCell(oldX, oldY);

	if (oldCell == nullptr)
		return false;

	Cell* newCell = getCell(newX, newY);

	oldCell->removeRobot();

	newCell->placeRobot(robot);

	robot->setPosition(newX, newY);

	return true;
}

void GameField::generateCellStatuses(Cell& cell, int difficulty)
{
	difficulty = std::max(1, difficulty);

	int weights[3] =
	{
		std::max(1, STATUS_COUNT_WEIGHTS[0] / difficulty),
		STATUS_COUNT_WEIGHTS[1],
		STATUS_COUNT_WEIGHTS[2]
	};

	std::discrete_distribution<int> statusCount(
		std::begin(weights),
		std::end(weights)
	);

	int count = statusCount(randomGenerator);

	for (int i = 0; i < count; i++)
	{
		cell.addStatus(
			createRandomStatus()
		);
	}
}

GameField::~GameField()
{
	for (int i = 0; i < height; i++)
	{
		delete[] cells[i];
	}

	delete[] cells;
}

void GameField::generateField(int difficulty)
{
	std::bernoulli_distribution wallDistribution(WALL_PROBABILITY);

	std::discrete_distribution<int> difficultyDistribution(
		std::begin(CELL_DIFFICULTY_WEIGHTS),
		std::end(CELL_DIFFICULTY_WEIGHTS)
	);

	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			bool passable = !wallDistribution(randomGenerator);

			int cellDifficulty = passable
				? difficultyDistribution(randomGenerator) + MIN_CELL_DIFFICULTY
				: 0;

			cells[y][x] = Cell(passable, cellDifficulty);

			if (passable)
			{
				generateCellStatuses(cells[y][x], difficulty);
			}
		}
	}

	cells[0][0] = Cell(true, 1);
}

std::unique_ptr<IStatus> GameField::createRandomStatus()
{
	std::uniform_int_distribution<int> distribution(0, STATUS_TYPE_COUNT - 1);

	switch (distribution(randomGenerator))
	{
	case 0:
		return std::make_unique<SlowStatus>(SLOW_DURATION);

	case 1:
		return std::make_unique<BurnStatus>(BURN_DURATION, BURN_DAMAGE);

	case 2:
		return std::make_unique<ShieldStatus>(SHIELD_STRENGTH);

	case 3:
		return std::make_unique<OverloadStatus>();
	}

	return nullptr;
}
