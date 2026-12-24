#pragma once

enum class MoveResult
{
	Moved,
	Interacted,
	InvalidPosition,
	Blocked,
	NotEnoughEnergy,
	NotEnoughSpeed
};
