#pragma once

#include <memory>

#include "Level.h"
class Robot;

class LevelGenerator
{

public:
	virtual ~LevelGenerator() = default;

	virtual std::unique_ptr<Level> generate(
		int level,
		Robot& player
	) = 0;

	virtual bool hasNextLevel(int level) const = 0;
};
