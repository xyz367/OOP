#pragma once

#include "Game.h"
#include "GameMode.h"
#include "InputSystem.h"
#include "Renderer.h"
#include "SaveSystem.h"

class Menu
{

private:
	InputSystem input;
	Renderer renderer;
	SaveSystem saves;
	bool loadRequested = false;

public:
	void run();

private:
	GameMode readMode() const;

	int readChoice(int minimum, int maximum) const;

	bool readTarget(AbilityContext& context) const;

	void pause() const;

	void configureControls();

	template <class Generator>
	void startGame(Generator generator);

	template <class Generator>
	bool chooseRewards(Game<Generator>& game);
};

template <class Generator>
bool Menu::chooseRewards(Game<Generator>& game)
{
	const AbilityType types[] = {
		AbilityType::Heal, AbilityType::AreaAttack,
		AbilityType::RangedAttack, AbilityType::Teleport
	};

	while (game.consumeLevelUp())
	{
		std::vector<AbilityType> available;

		for (AbilityType type : types)
		{
			if (!game.getPlayer().hasAbility(type))
				available.push_back(type);
		}

		renderer.showLevelUpChoices(available);
		int choice = readChoice(1, static_cast<int>(available.size()) + 1);

		if (choice == 0)
			return false;

		if (choice <= static_cast<int>(available.size()))
		{
			game.addPlayerAbility(available[choice - 1]);
		}
		else
		{
			renderer.showUpgradeChoices(game.getPlayer());
			int ability = readChoice(1, game.getPlayer().getAbilityCount());

			if (ability == 0)
				return false;

			game.upgradePlayerAbility(ability - 1);
		}
	}

	return true;
}

template <class Generator>
void Menu::startGame(Generator generator)
{
	bool restoring = loadRequested;
	Game<Generator> game(std::move(generator), !restoring);

	if (restoring)
	{
		saves.restore(game);
		loadRequested = false;
	}

	if (!restoring && game.getState() == GameState::Playing)
	{
		renderer.showStartingAbilities();
		int choice = readChoice(1, 4);

		if (choice == 0)
			return;

		const AbilityType types[] = {
			AbilityType::Heal, AbilityType::AreaAttack,
			AbilityType::RangedAttack, AbilityType::Teleport
		};
		game.addPlayerAbility(types[choice - 1]);
	}

	while (game.getState() == GameState::Playing)
	{
		if (!chooseRewards(game))
			return;

		game.update();

		if (game.getState() != GameState::Playing)
			break;

		renderer.draw(game.getField(), game.getPlayer());
		renderer.showMessage("Enter command:");
		Command command = input.readCommand();

		if (command == Command::Exit)
			return;

		if (command == Command::ChangeRenderMode)
		{
			renderer.nextRenderMode();
		}
		else if (command == Command::PassTurn)
		{
			game.endPlayerTurn();
		}
		else if (command >= Command::Ability1 && command <= Command::Ability4)
		{
			int index = static_cast<int>(command) - static_cast<int>(Command::Ability1);
			const IAbility* ability = game.getPlayer().getAbility(index);
			AbilityContext context;

			if (ability && ability->needsTarget() && !readTarget(context))
				return;

			AbilityResult result = game.usePlayerAbility(index, context);

			if (result != AbilityResult::Success)
			{
				renderer.showAbilityResult(result);
				pause();
			}
		}
		else if (command >= Command::MoveUp && command <= Command::MoveRight)
		{
			MoveResult result = game.movePlayer(command);

			if (result != MoveResult::Moved && result != MoveResult::Interacted)
			{
				renderer.showMoveResult(result);
				pause();
			}
		}
		else if (command == Command::Save)
		{
			renderer.showMessage(saves.save("save.txt", game)
				? "Game saved." : saves.getError());

			pause();
		}
		else if (command == Command::Load)
		{
			if (saves.load("save.txt"))
			{
				loadRequested = true;
				return;
			}

			renderer.showMessage(saves.getError());
			pause();
		}
		else
		{
			renderer.showMessage("Unknown command.");
			pause();
		}
	}

	if (game.getState() == GameState::LevelError)
	{
		renderer.showMessage("Failed to generate level.");
		return;
	}

	renderer.draw(game.getField(), game.getPlayer());
	renderer.showMessage(game.getState() == GameState::Won
		? "Congratulations! You win!" : "Game Over!");

	pause();
}
