#pragma once

#include <string>
#include <vector>

#include "Command.h"

class InputSystem
{

private:
	std::vector<char> keys;

public:
	InputSystem();

	bool loadControls(const std::string& path);

	char getKey(Command command) const;

	Command readCommand() const;

	bool readNumber(int& value) const;

	bool isClosed() const;

	void waitForEnter() const;
};
