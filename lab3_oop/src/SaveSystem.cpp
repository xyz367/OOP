#include "SaveSystem.h"

#include <cstdio>
#include <filesystem>
#include <iomanip>

#include "Constants.h"
#include "Statuses/SlowStatus.h"
#include "Statuses/OverloadStatus.h"
#include "Statuses/BurnStatus.h"
#include "Statuses/ShieldStatus.h"

const std::string& SaveSystem::getError() const
{
	return error;
}

GameMode SaveSystem::getMode() const
{
	return mode;
}

FixedLevelStrategy SaveSystem::fixedGenerator() const
{
	return FixedLevelStrategy(files);
}

void SaveSystem::writeGenerator(std::ostream& out, const FixedLevelStrategy& generator) const
{
	out << "FIXED " << generator.levelFiles.size() << '\n';

	for (const std::string& file : generator.levelFiles)
		out << std::quoted(file) << '\n';
}

bool SaveSystem::finishSave(std::ofstream& out, const std::string& path)
{
	out.close();

	if (!out)
	{
		std::remove((path + ".tmp").c_str());
		error = "Cannot finish writing save file.";
		return false;
	}

	SaveSystem check;

	if (!check.load(path + ".tmp"))
	{
		std::remove((path + ".tmp").c_str());
		error = "Written game state does not pass save validation.";
		return false;
	}

	namespace fs = std::filesystem;
	const std::string temporary = path + ".tmp";
	const std::string backup = path + ".bak";
	std::error_code fileError;
	bool hadPreviousSave = fs::exists(path, fileError);

	if (fileError)
	{
		std::remove(temporary.c_str());
		error = "Cannot check previous save file.";
		return false;
	}

	if (hadPreviousSave)
	{
		// Never overwrite a backup left by an earlier failed operation.
		if (!fs::is_regular_file(path, fileError) || fileError ||
			fs::exists(backup, fileError) || fileError)
		{
			std::remove(temporary.c_str());
			error = "Cannot replace save: invalid destination or existing backup " + backup;
			return false;
		}

		fs::rename(path, backup, fileError);

		if (fileError)
		{
			std::remove(temporary.c_str());
			error = "Cannot create backup of previous save.";
			return false;
		}
	}

	fs::rename(temporary, path, fileError);

	if (fileError)
	{
		error = "Cannot install new save file.";

		if (hadPreviousSave)
		{
			std::error_code restoreError;
			fs::rename(backup, path, restoreError);
			error += restoreError
				? " Previous save remains in " + backup
				: " Previous save restored.";
		}

		std::remove(temporary.c_str());
		return false;
	}

	if (hadPreviousSave)
		fs::remove(backup, fileError);

	return true;
}

void SaveSystem::writeStatuses(std::ostream& out, const std::vector<std::unique_ptr<IStatus>>& statuses) const
{
	out << statuses.size() << '\n';

	for (const auto& status : statuses)
	{
		out << static_cast<int>(status->getType()) << ' ';

		switch (status->getType())
		{
		case StatusType::Slow:
			out << static_cast<const SlowStatus&>(*status).duration << " 0";
			break;

		case StatusType::Overload:
			out << static_cast<const OverloadStatus&>(*status).expired << " 0";
			break;

		case StatusType::Burn:
		{
			const auto& burn = static_cast<const BurnStatus&>(*status);
			out << burn.duration << ' ' << burn.damagePerTurn;
			break;
		}

		case StatusType::Shield:
			out << static_cast<const ShieldStatus&>(*status).shield << " 0";
			break;
		}

		out << '\n';
	}
}

bool SaveSystem::readStatuses(std::istream& in, std::vector<std::unique_ptr<IStatus>>& statuses, bool cell) const
{
	int count;

	if (!(in >> count) || count < 0 || count > (cell ? MAX_CELL_STATUSES : STATUS_TYPE_COUNT))
		return false;

	bool seen[STATUS_TYPE_COUNT] = {};

	for (int i = 0; i < count; ++i)
	{
		int type, value, damage;

		if (!(in >> type >> value >> damage) || type < 0 || type >= STATUS_TYPE_COUNT ||
			value < 0 || value > 1000000 || damage < 0 || damage > 1000000 ||
			(!cell && seen[type]))
			return false;

		seen[type] = true;

		if (type != static_cast<int>(StatusType::Burn) && damage != 0)
			return false;

		switch (static_cast<StatusType>(type))
		{
		case StatusType::Slow:
			statuses.push_back(std::make_unique<SlowStatus>(value));
			break;

		case StatusType::Overload:
		{
			if (value > 1)
				return false;

			auto status = std::make_unique<OverloadStatus>();
			status->expired = value != 0;
			statuses.push_back(std::move(status));
			break;
		}

		case StatusType::Burn:
			statuses.push_back(std::make_unique<BurnStatus>(value, damage));
			break;

		case StatusType::Shield:
			statuses.push_back(std::make_unique<ShieldStatus>(value));
			break;
		}
	}

	return true;
}

void SaveSystem::writeRobot(std::ostream& out, const Robot& robot) const
{
	out << robot.health << ' ' << robot.maxHealth << ' ' << robot.attack << ' '
		<< robot.energy << ' ' << robot.maxEnergy << ' ' << robot.experience << ' '
		<< robot.experienceToNextLevel << ' ' << robot.speed << ' ' << robot.maxSpeed << ' '
		<< robot.visionRange << ' ' << robot.level << ' ' << robot.enemy << ' '
		<< robot.x << ' ' << robot.y << ' ' << robot.pendingLevelUps << '\n';

	out << robot.abilities.size() << '\n';

	for (const auto& ability : robot.abilities)
		out << static_cast<int>(ability->getType()) << ' ' << ability->getUpgradeLevel() << '\n';

	writeStatuses(out, robot.statuses);
}

bool SaveSystem::readRobot(std::istream& in, Robot& robot, bool enemy) const
{
	if (!(in >> robot.health >> robot.maxHealth >> robot.attack
		>> robot.energy >> robot.maxEnergy >> robot.experience
		>> robot.experienceToNextLevel >> robot.speed >> robot.maxSpeed
		>> robot.visionRange >> robot.level >> robot.enemy
		>> robot.x >> robot.y >> robot.pendingLevelUps))
		return false;

	if (robot.enemy != enemy || robot.level < 1 || robot.level > 10000 ||
		robot.maxHealth != DEFAULT_HEALTH + (robot.level - 1) * HEALTH_PER_LEVEL ||
		robot.attack != DEFAULT_ATTACK + (robot.level - 1) * ATTACK_PER_LEVEL ||
		robot.maxEnergy != DEFAULT_ENERGY + (robot.level - 1) * ENERGY_PER_LEVEL ||
		robot.maxSpeed != DEFAULT_SPEED + (robot.level - 1) * SPEED_PER_LEVEL ||
		robot.experienceToNextLevel != EXPERIENCE_TO_NEXT_LEVEL + (robot.level - 1) * EXPERIENCE_STEP ||
		robot.visionRange != DEFAULT_VISION || robot.health < 0 || robot.health > robot.maxHealth ||
		robot.energy < 0 ||
			robot.energy > robot.maxEnergy ||
			robot.speed < 0 ||
			robot.speed > robot.maxSpeed ||
		robot.experience < 0 || robot.experience >= robot.experienceToNextLevel ||
		robot.pendingLevelUps < 0 || robot.pendingLevelUps >= robot.level)
		return false;

	int count;

	if (!(in >> count) || count < (enemy ? 0 : 1) || count > 4)
		return false;

	for (int i = 0; i < count; ++i)
	{
		int type, upgrades;

		if (!(in >> type >> upgrades) || type < 0 || type > 3 || upgrades < 0 || upgrades > 10000 ||
			robot.hasAbility(static_cast<AbilityType>(type)))
			return false;

		std::unique_ptr<IAbility> ability;

		switch (static_cast<AbilityType>(type))
		{
		case AbilityType::Heal:
			ability = std::make_unique<HealAbility>();
			break;

		case AbilityType::AreaAttack:
			ability = std::make_unique<AreaAttackAbility>();
			break;

		case AbilityType::RangedAttack:
			ability = std::make_unique<RangedAttackAbility>();
			break;

		case AbilityType::Teleport:
			ability = std::make_unique<TeleportAbility>();
			break;
		}

		for (int upgrade = 0; upgrade < upgrades; ++upgrade)
			ability->upgrade();

		if (ability->getUpgradeLevel() != upgrades)
			return false;

		robot.addAbility(std::move(ability));
	}

	return readStatuses(in, robot.statuses, false);
}

void SaveSystem::writeLevel(std::ostream& out, const Level& savedLevel, const Robot& savedPlayer) const
{
	const GameField& field = savedLevel.getField();
	out << field.getWidth() << ' ' << field.getHeight() << '\n';
	out << field.randomGenerator << '\n';

	for (int y = 0; y < field.getHeight(); ++y)

		for (int x = 0; x < field.getWidth(); ++x)
		{
			const Cell& cell = *field.getCell(x, y);
			out << cell.passable << ' ' << cell.difficulty << ' ' << cell.discovered << '\n';
			writeStatuses(out, cell.statuses);
		}

	writeRobot(out, savedPlayer);
	out << savedLevel.getEnemies().size() << '\n';

	for (const Robot& enemy : savedLevel.getEnemies())
		writeRobot(out, enemy);
}

bool SaveSystem::readFile(std::istream& in)
{
	std::string magic, kind;
	int version;

	if (!(in >> magic >> version >> kind) || magic != "SIGI_SAVE" || version != 1)
		return false;

	int levelCount;

	if (kind == "FIXED")
	{
		if (!(in >> levelCount) || levelCount < 1 || levelCount > 1000)
			return false;

		for (int i = 0; i < levelCount; ++i)
		{
			std::string path;

			if (!(in >> std::quoted(path)) || path.empty() || path.size() > 4096)
				return false;

			files.push_back(path);
		}

		mode = GameMode::FixedLevels;
	}
	else if (kind == "RANDOM")
	{
		if (!(in >> levelCount >> width >> height >> baseEnemies) ||
			(levelCount != 0 &&
				levelCount != 3) ||
				width < MIN_FIELD_SIZE ||
				width > MAX_FIELD_SIZE ||
			height < MIN_FIELD_SIZE ||
				height > MAX_FIELD_SIZE ||
				baseEnemies < 0 ||
				baseEnemies > width * height - 1)
			return false;

		mode = levelCount == 0 ? GameMode::Endless : GameMode::RandomLevels;
	}
	else
		return false;

	if (!(in >> levelNumber >> turnStarted >> gameRandom) ||
		levelNumber < 1 ||
		levelNumber > 10000 ||
		(levelCount > 0 && levelNumber > levelCount))
		return false;

	int fieldWidth, fieldHeight;

	if (!(in >> fieldWidth >> fieldHeight) ||
		fieldWidth < MIN_FIELD_SIZE ||
		fieldWidth > MAX_FIELD_SIZE ||
		fieldHeight < MIN_FIELD_SIZE || fieldHeight > MAX_FIELD_SIZE ||
		(kind == "RANDOM" && (fieldWidth != width || fieldHeight != height)))
		return false;

	level = std::make_unique<Level>(fieldWidth, fieldHeight, 0, 1, false);
	GameField& field = level->getField();

	if (!(in >> field.randomGenerator))
		return false;

	for (int y = 0; y < fieldHeight; ++y)

		for (int x = 0; x < fieldWidth; ++x)
		{
			Cell& cell = *field.getCell(x, y);

			if (!(in >> cell.passable >> cell.difficulty >> cell.discovered) ||
				(cell.passable &&
					(cell.difficulty < MIN_CELL_DIFFICULTY ||
					cell.difficulty > MAX_CELL_DIFFICULTY)) ||
				(!cell.passable &&
					cell.difficulty != 0) ||
					!readStatuses(in, cell.statuses, true) ||
				(!cell.passable && !cell.statuses.empty()))
				return false;
		}

	if (!readRobot(in, player, false) || !player.isAlive() ||
		!field.placeRobot(&player, player.x, player.y))
		return false;

	int count;

	if (!(in >> count) || count < 0 || count >= fieldWidth * fieldHeight)
		return false;

	auto& enemies = level->getEnemies();
	enemies.reserve(count);

	for (int i = 0; i < count; ++i)
	{
		enemies.emplace_back(true);
		Robot& enemy = enemies.back();

		if (!readRobot(in, enemy, true))
			return false;

		if (enemy.isAlive())
		{
			if (!field.placeRobot(&enemy, enemy.x, enemy.y))
				return false;
		}
		else if (enemy.x != -1 || enemy.y != -1)
			return false;
	}

	std::string extra;
	return !(in >> extra) && in.eof() && !in.bad();
}

bool SaveSystem::load(const std::string& path)
{
	std::ifstream in(path, std::ios::binary | std::ios::ate);

	if (!in)
	{
		error = "Cannot open save file.";
		return false;
	}

	if (in.tellg() < 0 || in.tellg() > 4 * 1024 * 1024)
	{
		error = "Save file is too large or unreadable.";
		return false;
	}

	in.seekg(0);
	SaveSystem candidate;

	if (!candidate.readFile(in))
	{
		error = "Invalid or incomplete save file.";
		return false;
	}

	*this = std::move(candidate);
	level->getField().getCell(player.x, player.y)->placeRobot(&player);
	error.clear();
	return true;
}
