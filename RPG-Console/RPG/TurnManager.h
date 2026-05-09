#pragma once
#include <Windows.h>
#include <string>
#include <vector>
#include "EntitiesManager.h"
#include "TextManager.h"
#include "InputManager.h"

class TurnManager
{
private:
	int turn;

	EntitiesManager manager;
	TextManager actionText;
	InputManager inputManager;

	Utils utils;

public:
	void StartCombat();

	bool PlayCombat(EntitiesManager& manager);
};

