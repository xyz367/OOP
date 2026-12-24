#pragma once

#include "GameField.h"
#include "RenderMode.h"
#include <string>
#include <vector>

#include "Abilities/AbilityResult.h"
#include "Moveresult.h"

class Renderer
{

private:
	RenderMode mode = RenderMode::Normal;
	std::vector<std::string> controls;
	std::vector<char> abilityKeys = {'1', '2', '3', '4'};

public:
	void draw(const GameField& field, const Robot& player) const;

	void showMessage(const std::string& message) const;

	void setControls(const std::vector<std::string>& controls,
					 const std::vector<char>& abilityKeys);

	void showMenu() const;

	void showStartingAbilities() const;

	void showLevelUpChoices(const std::vector<AbilityType>& abilities) const;

	void showUpgradeChoices(const Robot& player) const;

	void showMoveResult(MoveResult result) const;

	void showAbilityResult(AbilityResult result) const;

	void nextRenderMode();

	std::string getRenderModeName() const;

private:
	std::string getAbilityTypeName(AbilityType type) const;

	void clearScreen() const;

	void drawPlayerInfo(const Robot& player) const;

	void drawLegend() const;

	void drawControls() const;

	void drawAbilities(const Robot& player) const;

	std::string getCellSymbol(const Cell& cell) const;
};
