#include "FixedLevelStrategy.h"

#include <fstream>
#include <utility>

#include "Constants.h"
#include "Statuses/SlowStatus.h"
#include "Statuses/BurnStatus.h"
#include "Statuses/ShieldStatus.h"
#include "Statuses/OverloadStatus.h"

FixedLevelStrategy::FixedLevelStrategy(std::vector<std::string> levelFiles)
	: levelFiles(std::move(levelFiles))
{
}

int FixedLevelStrategy::getLevelCount() const
{
	return static_cast<int>(levelFiles.size());
}

bool FixedLevelStrategy::hasNextLevel(int level) const
{
	return level < getLevelCount();
}

std::unique_ptr<Level> FixedLevelStrategy::generate(int level, Robot& player)
{
	if (level < 1 || level > getLevelCount())
		return nullptr;

	std::ifstream file(levelFiles[level - 1]);
	int width;
	int height;
	int enemyCount;

	if (!(file >> width >> height >> enemyCount))
		return nullptr;

	if (width < MIN_FIELD_SIZE || width > MAX_FIELD_SIZE ||
		height < MIN_FIELD_SIZE || height > MAX_FIELD_SIZE ||
		enemyCount < 0 || enemyCount > width * height - 1)
	{
		return nullptr;
	}

	auto result = std::make_unique<Level>(width, height, 0, 1, false);
	GameField& field = result->getField();

	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			std::string token;

			if (!(file >> token))
				return nullptr;

			Cell& cell = *field.getCell(x, y);

			if (token == "#")
			{
				cell = Cell(false, 0);
				continue;
			}

			if (token.size() > 1 + MAX_CELL_STATUSES ||
				token[0] < '0' + MIN_CELL_DIFFICULTY ||
				token[0] > '0' + MAX_CELL_DIFFICULTY)
			{
				return nullptr;
			}

			cell = Cell(true, token[0] - '0');

			for (std::size_t i = 1; i < token.size(); ++i)
			{
				switch (token[i])
				{
				case 'S':
					cell.addStatus(std::make_unique<SlowStatus>(SLOW_DURATION));
					break;

				case 'B':
					cell.addStatus(std::make_unique<BurnStatus>(BURN_DURATION, BURN_DAMAGE));
					break;

				case 'H':
					cell.addStatus(std::make_unique<ShieldStatus>(SHIELD_STRENGTH));
					break;

				case 'O':
					cell.addStatus(std::make_unique<OverloadStatus>());
					break;

				default:
					return nullptr;
				}
			}
		}
	}

	if (!field.canPlaceRobot(0, 0))
		return nullptr;

	std::vector<Robot>& enemies = result->getEnemies();
	enemies.reserve(enemyCount);

	const int maxEnemyRank = 1000;

	for (int i = 0; i < enemyCount; ++i)
	{
		int x;
		int y;
		int rank;

		if (!(file >> x >> y >> rank))
			return nullptr;

		if ((x == 0 && y == 0) || !field.canPlaceRobot(x, y) ||
			rank < 1 || rank > maxEnemyRank)
		{
			return nullptr;
		}

		enemies.emplace_back(true);
		Robot& enemy = enemies.back();
		enemy.setStartingLevel(rank);

		if (!field.placeRobot(&enemy, x, y))
			return nullptr;
	}

	std::string extra;

	if (file >> extra)
		return nullptr;

	if (file.bad() || !field.placeRobot(&player, 0, 0))
		return nullptr;

	return result;
}
