#pragma once

// Параметры робота
constexpr int DEFAULT_HEALTH = 100;
constexpr int DEFAULT_ATTACK = 20;
constexpr int DEFAULT_ENERGY = 100;
constexpr int DEFAULT_SPEED = 5;
constexpr int DEFAULT_LEVEL = 1;
constexpr int DEFAULT_EXPERIENCE = 0;
constexpr int DEFAULT_VISION = 3;

// Улучшения при повышении уровня
constexpr int HEALTH_PER_LEVEL = 20;
constexpr int ATTACK_PER_LEVEL = 5;
constexpr int ENERGY_PER_LEVEL = 10;
constexpr int SPEED_PER_LEVEL = 1;

// Опыт
constexpr int EXPERIENCE_FOR_INTERACTION = 10;
constexpr int EXPERIENCE_FOR_KILL = 50;
constexpr int EXPERIENCE_TO_NEXT_LEVEL = 100;
constexpr int EXPERIENCE_STEP = 50;

// Энергия
constexpr int INTERACTION_ENERGY_COST = 50;

// Игровое поле
constexpr int MIN_FIELD_SIZE = 5;
constexpr int MAX_FIELD_SIZE = 30;
constexpr int MIN_CELL_DIFFICULTY = 1;
constexpr int MAX_CELL_DIFFICULTY = 5;
constexpr double WALL_PROBABILITY = 0.2;

constexpr int CELL_DIFFICULTY_WEIGHTS[5] =
{
	40,
	25,
	20,
	10,
	 5
};

// Способности

// Area Attack
constexpr int AREA_ATTACK_RADIUS = 1;
constexpr int AREA_ATTACK_ENERGY_COST = 30;
constexpr int AREA_ATTACK_RADIUS_UPGRADE = 1;

// Heal
constexpr int HEAL_AMOUNT = 30;
constexpr int HEAL_ENERGY_COST = 20;
constexpr int HEAL_UPGRADE_AMOUNT = 10;

// Ranged Attack
constexpr int RANGED_ATTACK_DAMAGE = 20;
constexpr int RANGED_ATTACK_DAMAGE_UPGRADE = 5;
constexpr int RANGED_ATTACK_ENERGY_COST = 15;
constexpr int RANGED_ATTACK_MAX_DISTANCE = 3;

// Teleport
constexpr int TELEPORT_ENERGY_COST = 25;
constexpr int TELEPORT_MAX_DISTANCE = 5;
constexpr int TELEPORT_ENERGY_REDUCTION = 5;
constexpr int TELEPORT_MIN_ENERGY_COST = 5;

// Статусы
constexpr int SLOW_DURATION = 1;
constexpr int BURN_DAMAGE = 5;
constexpr int BURN_DURATION = 3;
constexpr int SHIELD_STRENGTH = 20;

constexpr int MAX_CELL_STATUSES = 2;

constexpr int STATUS_COUNT_WEIGHTS[3] =
{
	80,
	17,
	3
};

constexpr int STATUS_TYPE_COUNT = 4;

// Визуализация
constexpr int CELL_SYMBOL_WIDTH = 4;

constexpr const char* PLAYER_TILE = "[ P ]";
constexpr const char* ENEMY_TILE = "[ E ]";
constexpr const char* WALL_TILE = "[###]";
constexpr const char* UNKNOWN_TILE = "[???]";

constexpr char SLOW_SYMBOL = 'S';
constexpr char BURN_SYMBOL = 'B';
constexpr char SHIELD_SYMBOL = 'H';
constexpr char OVERLOAD_SYMBOL = 'O';

constexpr char EMPTY_STATUS_SYMBOL = '_';

// Параметры запуска игры
constexpr int DEFAULT_FIELD_WIDTH = 10;
constexpr int DEFAULT_FIELD_HEIGHT = 10;
constexpr int DEFAULT_ENEMY_COUNT = 5;
