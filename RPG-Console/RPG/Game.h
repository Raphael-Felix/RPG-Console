#pragma once

#include "TurnManager.h"
#include "InputManager.h"

#include "Map.h"

#include "Hero.h"
#include "Enemy.h"

#include "SunClass.h"
#include "RainClass.h"
#include "StormClass.h"
#include "RainbowClass.h"
#include "SnowClass.h"

#include "PonyRace.h"
#include "HorseRace.h"
#include "DonkeyRace.h"
#include "UnicornRace.h"
#include "ZebraRace.h"

enum class GameState {
	Menu,
	Start,
	Play,
	Fight,
	FinalCombat,
	Defeat,
	End,
	Quit
};

class Game
{
private:
	EntitiesManager entitiesManager;
	TurnManager turnManager;
	TextManager textManager;
	InputManager inputManager;

	GameState state;

	Map* map;

	Utils utils;

	int fightsWon;
	bool isRunning;

public:
	// Game architecture
	void Initialize();
	void Loop();
	void Shutdown();

	// states
	void ShowMenu();

	void CharacterCreation();

	void PlayGame();

	void PrepareFight();
	void Fight();

	void FinalCombat();

	void ShowDefeatMenu();

	void ShowEndGameMenu();
};

