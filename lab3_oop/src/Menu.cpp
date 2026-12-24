#include "Menu.h"

#include <string>

#include "Constants.h"
#include "FixedLevelStrategy.h"
#include "RandomLevelGenerator.h"

void Menu::run()
{
	if (!input.loadControls("controls.txt"))
		renderer.showMessage("Invalid or missing controls.txt; default controls applied.");

	configureControls();

	while (true)
	{
		switch (loadRequested ? saves.getMode() : readMode())
		{
		case GameMode::FixedLevels:
			startGame(loadRequested ? saves.fixedGenerator() : FixedLevelStrategy({
				"levels/level1.txt",
				"levels/level2.txt"
			}));
			break;

		case GameMode::RandomLevels:
			startGame(loadRequested ? saves.randomGenerator<3>() : RandomLevelGenerator<3>(
				DEFAULT_FIELD_WIDTH,
				DEFAULT_FIELD_HEIGHT,
				DEFAULT_ENEMY_COUNT
			));
			break;

		case GameMode::Endless:
			startGame(loadRequested ? saves.randomGenerator<0>() : RandomLevelGenerator<0>(
				DEFAULT_FIELD_WIDTH,
				DEFAULT_FIELD_HEIGHT,
				DEFAULT_ENEMY_COUNT
			));
			break;

		case GameMode::LoadGame:

			if (saves.load("save.txt"))
				loadRequested = true;
			else
				renderer.showMessage(saves.getError());

			break;

		case GameMode::Exit:
			return;
		}
	}
}

GameMode Menu::readMode() const
{
	renderer.showMenu();

	switch (readChoice(0, 4))
	{
	case 1:
		return GameMode::FixedLevels;

	case 2:
		return GameMode::RandomLevels;

	case 3:
		return GameMode::Endless;

	case 4:
		return GameMode::LoadGame;

	default:
		return GameMode::Exit;
	}
}

int Menu::readChoice(int minimum, int maximum) const
{
	while (true)
	{
		int choice;

		if (input.readNumber(choice) && choice >= minimum && choice <= maximum)
			return choice;

		if (input.isClosed())
			return 0;

		renderer.showMessage("Invalid choice. Try again:");
	}
}

bool Menu::readTarget(AbilityContext& context) const
{
	renderer.showMessage("Target X:");

	while (!input.readNumber(context.targetX))
	{
		if (input.isClosed())
			return false;

		renderer.showMessage("Invalid coordinate. Target X:");
	}

	renderer.showMessage("Target Y:");

	while (!input.readNumber(context.targetY))
	{
		if (input.isClosed())
			return false;

		renderer.showMessage("Invalid coordinate. Target Y:");
	}

	return true;
}

void Menu::pause() const
{
	renderer.showMessage("Press Enter to continue...");
	input.waitForEnter();
}

void Menu::configureControls()
{
	const std::string descriptions[] = {
		"", "Up", "Down", "Left", "Right", "End turn",
		"Ability 1", "Ability 2", "Ability 3", "Ability 4",
		"Change render mode", "Save", "Load", "Main menu (ends current game)"
	};
	std::vector<std::string> controls;

	for (int i = 1; i < static_cast<int>(Command::Count); ++i)
	{
		controls.push_back(std::string(1, input.getKey(static_cast<Command>(i)))
			+ " - " + descriptions[i]);
	}

	std::vector<char> abilityKeys;

	for (int i = static_cast<int>(Command::Ability1);
		 i <= static_cast<int>(Command::Ability4); ++i)
	{
		abilityKeys.push_back(input.getKey(static_cast<Command>(i)));
	}

	renderer.setControls(controls, abilityKeys);
}
