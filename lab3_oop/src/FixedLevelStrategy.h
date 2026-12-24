#pragma once

#include <string>
#include <vector>

#include "LevelGenerator.h"

class FixedLevelStrategy : public LevelGenerator
{
	friend class SaveSystem;

private:
	std::vector<std::string> levelFiles;

public:
	explicit FixedLevelStrategy(std::vector<std::string> levelFiles);

	int getLevelCount() const;

	std::unique_ptr<Level> generate(int level, Robot& player) override;

	bool hasNextLevel(int level) const override;
};
