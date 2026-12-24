#include "Renderer.h"
#include "Constants.h"

#include <iostream>
#include <cstdlib>

const std::string RED = "\033[31m";
const std::string YELLOW = "\033[33m";
const std::string GREEN = "\033[32m";
const std::string RESET = "\033[0m";

void Renderer::draw(const GameField& field, const Robot& player) const
{
	clearScreen();
	drawPlayerInfo(player);

	std::cout << '\n';

	for (int y = 0; y < field.getHeight(); y++)
	{
		for (int x = 0; x < field.getWidth(); x++)
		{
			Cell* cell = field.getCell(x, y);

			if (!cell->isDiscovered())
			{
				std::cout << UNKNOWN_TILE;
			}
			else
			{
				std::cout << getCellSymbol(*cell);
			}

			std::cout << ' ';
		}

		std::cout << '\n';
	}

	std::cout << '\n';

	drawAbilities(player);

	std::cout << '\n';

	drawLegend();

	std::cout << '\n';

	drawControls();
}

void Renderer::showMessage(const std::string& message) const
{
	std::cout << '\n'
			  << message
			  << "\n";
}

void Renderer::nextRenderMode()
{
	switch (mode)
	{
	case RenderMode::Normal:
		mode = RenderMode::EnemyHighlight;
		break;

	case RenderMode::EnemyHighlight:
		mode = RenderMode::WallHighlight;
		break;

	case RenderMode::WallHighlight:
		mode = RenderMode::StatusHighlight;
		break;

	case RenderMode::StatusHighlight:
		mode = RenderMode::Normal;
		break;
	}
}

std::string Renderer::getRenderModeName() const
{
	switch (mode)
	{
	case RenderMode::Normal:
		return "Normal";

	case RenderMode::EnemyHighlight:
		return "Enemy Highlight";

	case RenderMode::WallHighlight:
		return "Wall Highlight";

	case RenderMode::StatusHighlight:
		return "Status Highlight";
	}

	return "Unknown";
}

void Renderer::clearScreen() const
{
#ifdef _WIN32
	std::system("cls");

#else
	std::system("clear");

#endif
}

void Renderer::drawPlayerInfo(const Robot& player) const
{
	std::cout << "=== Player ===\n";

	std::cout << "Health: "
			  << player.getHealth()
			  << '/'
			  << player.getMaxHealth()
			  << '\n';

	std::cout << "Energy: "
			  << player.getEnergy()
			  << '/'
			  << player.getMaxEnergy()
			  << '\n';

	std::cout << "Speed: "
			  << player.getSpeed()
			  << '/'
			  << player.getMaxSpeed()
			  << '\n';

	std::cout << "Attack: "
			  << player.getAttack()
			  << '\n';

	std::cout << "Level: "
			  << player.getLevel()
			  << '\n';

	std::cout << "Experience: "
			  << player.getExperience()
			  << '/'
			  << player.getExperienceToNextLevel()
			  << "\n\n";

	std::cout << "Statuses: ";

	const auto& statuses = player.getStatuses();

	if (statuses.empty())
	{
		std::cout << "None";
	}
	else
	{
		for (const auto& status : statuses)
		{
			std::cout
				<< status->getDescription()
				<< " ";
		}
	}

	std::cout << '\n';
}

void Renderer::drawLegend() const
{
	std::cout << "\n========== LEGEND ==========\n";

	std::cout << WALL_TILE << " Wall\n";

	std::cout << PLAYER_TILE << " Player\n";
	std::cout << ENEMY_TILE << " Enemy\n";

	std::cout << "\nStatuses:\n";
	std::cout << SLOW_SYMBOL << " - Slow\n";
	std::cout << BURN_SYMBOL << " - Burn\n";
	std::cout << SHIELD_SYMBOL << " - Shield\n";
	std::cout << OVERLOAD_SYMBOL << " - Overload\n";

	std::cout << "\nNumber = cell difficulty\n";

	std::cout << "============================\n";
}

void Renderer::drawControls() const
{
	std::cout << "Controls:\n";

	for (const std::string& line : controls)
		std::cout << line << '\n';

	std::cout << "Render mode: " << getRenderModeName() << '\n';
}

void Renderer::drawAbilities(const Robot& player) const
{
	std::cout << "Abilities:\n";

	if (player.getAbilityCount() == 0)
	{
		std::cout << "None\n\n";
		return;
	}

	for (int i = 0; i < player.getAbilityCount(); i++)
	{
		const IAbility* ability = player.getAbility(i);
		std::cout
			<< abilityKeys[i]
			<< " - "
			<< ability->getName()
			<< " ("
			<< ability->getEnergyCost()
			<< " energy)"
			<< '\n';
	}

	std::cout << '\n';
}

std::string Renderer::getCellSymbol(const Cell& cell) const
{
	std::string result;

	if (!cell.isPassable())
	{
		result = WALL_TILE;

		if (mode == RenderMode::WallHighlight)
		{
			return YELLOW + result + RESET;
		}

		return result;
	}

	if (cell.hasRobot())
	{
		Robot* robot = cell.getRobot();

		if (robot->isEnemy())
		{
			result = ENEMY_TILE;

			if (mode == RenderMode::EnemyHighlight)
			{
				return RED + result + RESET;
			}

			return result;
		}

		return PLAYER_TILE;
	}

	result = "[";

	result += std::to_string(cell.getDifficulty());
	result += cell.getStatusSymbol();

	while (result.size() < CELL_SYMBOL_WIDTH)
	{
		result += EMPTY_STATUS_SYMBOL;
	}

	result += "]";

	if (mode == RenderMode::StatusHighlight && !cell.getStatusSymbol().empty())
	{
		return GREEN + result + RESET;
	}

	return result;
}

void Renderer::setControls(const std::vector<std::string>& controls,
						   const std::vector<char>& abilityKeys)
{
	this->controls = controls;
	this->abilityKeys = abilityKeys;
}

void Renderer::showMenu() const
{
	std::cout << "\n=== MAIN MENU ===\n"
			  << "1. Fixed levels\n"
			  << "2. Random levels (3 levels)\n"
			  << "3. Endless mode\n"
			  << "4. Load saved game\n"
			  << "0. Exit\n> ";
}

void Renderer::showStartingAbilities() const
{
	std::cout << "Choose your starting ability:\n"
			  << "1. Heal\n2. Area Attack\n3. Ranged Attack\n4. Teleport\n> ";
}

std::string Renderer::getAbilityTypeName(AbilityType type) const
{
	switch (type)
	{
	case AbilityType::Heal:
		return "Heal";

	case AbilityType::AreaAttack:
		return "Area Attack";

	case AbilityType::RangedAttack:
		return "Ranged Attack";

	case AbilityType::Teleport:
		return "Teleport";
	}

	return "Unknown";
}

void Renderer::showLevelUpChoices(const std::vector<AbilityType>& abilities) const
{
	std::cout << "\n=== LEVEL UP ===\n";

	for (std::size_t i = 0; i < abilities.size(); ++i)
		std::cout << i + 1 << ". Get " << getAbilityTypeName(abilities[i]) << '\n';

	std::cout << abilities.size() + 1 << ". Upgrade an existing ability\n> ";
}

void Renderer::showUpgradeChoices(const Robot& player) const
{
	std::cout << "Choose ability to upgrade:\n";

	for (int i = 0; i < player.getAbilityCount(); ++i)
	{
		const IAbility* ability = player.getAbility(i);
		std::cout << i + 1 << ". " << ability->getName()
				  << " (Level " << ability->getUpgradeLevel() << ")\n";
	}

	std::cout << "> ";
}

void Renderer::showMoveResult(MoveResult result) const
{
	switch (result)
	{
	case MoveResult::Blocked:
		showMessage("Blocked!");
		break;

	case MoveResult::InvalidPosition:
		showMessage("Out of bounds!");
		break;

	case MoveResult::NotEnoughSpeed:
		showMessage("Not enough speed!");
		break;

	case MoveResult::NotEnoughEnergy:
		showMessage("Not enough energy!");
		break;

	default:
		break;
	}
}

void Renderer::showAbilityResult(AbilityResult result) const
{
	switch (result)
	{
	case AbilityResult::InvalidIndex:
		showMessage("No such ability!");
		break;

	case AbilityResult::NotEnoughEnergy:
		showMessage("Not enough energy!");
		break;

	case AbilityResult::Failed:
		showMessage("Ability failed!");
		break;

	case AbilityResult::Overloaded:
		showMessage("Robot is overloaded!");
		break;

	default:
		break;
	}
}
