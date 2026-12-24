#pragma once

#include <fstream>
#include <string>

#include "Game.h"
#include "GameMode.h"
#include "FixedLevelStrategy.h"
#include "RandomLevelGenerator.h"

class SaveSystem
{

private:
	std::string error;
	GameMode mode = GameMode::FixedLevels;
	std::vector<std::string> files;
	int width = 0;
	int height = 0;
	int baseEnemies = 0;
	int levelNumber = 1;
	bool turnStarted = false;
	Robot player{false};
	std::unique_ptr<Level> level;
	std::mt19937 gameRandom;

public:
	const std::string& getError() const;
	GameMode getMode() const;
	FixedLevelStrategy fixedGenerator() const;

	template <int Count>
	RandomLevelGenerator<Count> randomGenerator() const
	{
		return RandomLevelGenerator<Count>(width, height, baseEnemies);
	}

	template <class Generator>
	bool save(const std::string& path, const Game<Generator>& game);

	bool load(const std::string& path);

	template <class Generator>
	void restore(Game<Generator>& game);

private:
	void writeGenerator(std::ostream& out, const FixedLevelStrategy& generator) const;
	template <int Count>
	void writeGenerator(std::ostream& out, const RandomLevelGenerator<Count>& generator) const;

	bool finishSave(std::ofstream& out, const std::string& path);

	bool readFile(std::istream& in);

	void writeLevel(std::ostream& out, const Level& savedLevel, const Robot& savedPlayer) const;

	void writeRobot(std::ostream& out, const Robot& robot) const;

	bool readRobot(std::istream& in, Robot& robot, bool enemy) const;

	void writeStatuses(std::ostream& out, const std::vector<std::unique_ptr<IStatus>>& statuses) const;

	bool readStatuses(std::istream& in, std::vector<std::unique_ptr<IStatus>>& statuses, bool cell) const;
};

template <class Generator>
bool SaveSystem::save(const std::string& path, const Game<Generator>& game)
{
	error.clear();

	if (game.state != GameState::Playing || !game.level || !game.player.isAlive())
	{
		error = "The game cannot be saved in its current state.";
		return false;
	}

	std::ofstream out(path + ".tmp");

	if (!out)
	{
		error = "Cannot open save file for writing.";
		return false;
	}

	out << "SIGI_SAVE 1\n";
	writeGenerator(out, game.generator);
	out << game.currentLevel << ' ' << game.turnStarted << '\n';
	out << game.randomGenerator << '\n';
	writeLevel(out, *game.level, game.player);
	return finishSave(out, path);
}

template <int Count>
void SaveSystem::writeGenerator(std::ostream& out, const RandomLevelGenerator<Count>& generator) const
{
	out << "RANDOM " << Count << ' ' << generator.width << ' '
		<< generator.height << ' ' << generator.baseEnemyCount << '\n';
}

template <class Generator>
void SaveSystem::restore(Game<Generator>& game)
{
	game.player = std::move(player);
	game.level = std::move(level);
	game.currentLevel = levelNumber;
	game.turnStarted = turnStarted;
	game.randomGenerator = gameRandom;
	game.state = GameState::Playing;
	game.level->getField().getCell(game.player.getX(), game.player.getY())->placeRobot(&game.player);
}
