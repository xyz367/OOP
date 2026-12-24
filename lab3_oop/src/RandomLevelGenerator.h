#pragma once

#include "LevelGenerator.h"

template <int LevelCount>
class RandomLevelGenerator final : public LevelGenerator
{
	friend class SaveSystem;
	static_assert(LevelCount >= 0, "Level count must not be negative");

private:
	int width;
	int height;
	int baseEnemyCount;

public:
	RandomLevelGenerator(int width, int height, int baseEnemyCount);

	std::unique_ptr<Level> generate(int level, Robot& player) override;

	bool hasNextLevel(int level) const override;
};

template <int LevelCount>
RandomLevelGenerator<LevelCount>::RandomLevelGenerator(
	int width,
	int height,
	int baseEnemyCount
)
	: width(width),
	  height(height),
	  baseEnemyCount(baseEnemyCount)
{
}

template <int LevelCount>
std::unique_ptr<Level> RandomLevelGenerator<LevelCount>::generate(
	int level,
	Robot& player
)
{
	if (level < 1 || (LevelCount > 0 && level > LevelCount))
		return nullptr;

	const int enemyCount = baseEnemyCount + level - 1;

	auto result = std::make_unique<Level>(width, height, enemyCount, level);

	for (Robot& enemy : result->getEnemies())
	{
		enemy.setStartingLevel(level);
	}

	if (!result->placeRobots(player))
		return nullptr;

	return result;
}

template <int LevelCount>
bool RandomLevelGenerator<LevelCount>::hasNextLevel(int level) const
{
	return LevelCount == 0 || level < LevelCount;
}
