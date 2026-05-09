#pragma once
#include <string>
#include <conio.h>
#include "EntitiesManager.h"
#include "TextManager.h"

class InputManager
{
public:
	int MoveOnMap(std::vector<Entity*>& enemies, Entity* entity, int yMax, int xMax);

	int AskInput(TextManager& actionText, std::string msg);
	int AskInput(TextManager& actionText, EntitiesManager& manager, std::string msg, int turn);
	int AskInput(TextManager& actionText, TextManager& enemiesText, EntitiesManager& manager, std::string msg, int turn);
};

