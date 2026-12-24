#include "InputSystem.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>

InputSystem::InputSystem()
	: keys({'\0', 'W', 'S', 'A', 'D', 'P', '1', '2', '3', '4', 'V', 'K', 'L', 'M'})
{
}

bool InputSystem::loadControls(const std::string& path)
{
	keys = InputSystem().keys;
	const std::string names[] = {
		"None", "MoveUp", "MoveDown", "MoveLeft", "MoveRight", "PassTurn",
		"Ability1", "Ability2", "Ability3", "Ability4", "ChangeRenderMode",
		"Save", "Load", "Exit"
	};
	std::vector<char> loadedKeys(static_cast<int>(Command::Count), '\0');
	std::ifstream file(path);

	if (!file)
		return false;

	std::string name;

	while (file >> name)
	{
		std::string key;

		if (!(file >> key) || key.size() != 1)
			return false;

		int index = 1;

		while (index < static_cast<int>(Command::Count) && names[index] != name)
			++index;

		if (index == static_cast<int>(Command::Count) || loadedKeys[index] != '\0')
			return false;

		char normalized = static_cast<char>(std::toupper(static_cast<unsigned char>(key[0])));

		for (char assigned : loadedKeys)
		{
			if (assigned == normalized)
				return false;
		}

		loadedKeys[index] = normalized;
	}

	if (file.bad())
		return false;

	for (int i = 1; i < static_cast<int>(Command::Count); ++i)
	{
		if (loadedKeys[i] == '\0')
			return false;
	}

	keys = loadedKeys;
	return true;
}

char InputSystem::getKey(Command command) const
{
	int index = static_cast<int>(command);

	if (index <= 0 || index >= static_cast<int>(Command::Count))
		return '\0';

	return keys[index];
}

Command InputSystem::readCommand() const
{
	std::string token;

	if (!(std::cin >> token))
		return Command::Exit;

	if (token.size() != 1)
		return Command::None;

	char key = static_cast<char>(std::toupper(static_cast<unsigned char>(token[0])));

	for (int i = 1; i < static_cast<int>(Command::Count); ++i)
	{
		if (keys[i] == key)
			return static_cast<Command>(i);
	}

	return Command::None;
}

bool InputSystem::readNumber(int& value) const
{
	std::string token;

	if (!(std::cin >> token))
		return false;

	std::istringstream parser(token);
	char extra;
	return (parser >> value) && !(parser >> extra);
}

bool InputSystem::isClosed() const
{
	return std::cin.eof() || std::cin.bad();
}

void InputSystem::waitForEnter() const
{
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::cin.get();
}
