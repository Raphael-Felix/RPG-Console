#include "InputManager.h"

const char KEY_UP = 'H';
const char KEY_DOWN = 'P';
const char KEY_RIGHT = 'M';
const char KEY_LEFT = 'K';
const char KEY_ENTER = 13;
const char KEY_QUIT = 27;

int InputManager::MoveOnMap(std::vector<Entity*>& enemies, Entity* entity, int yMax, int xMax) {
	char dir = _getch();
	int move = 0;

	switch (dir) {
	case KEY_UP:
		if (entity->MoveY(enemies, 1, yMax) == true) {
			move = 1;
		}
		break;
	case KEY_DOWN:
		if (entity->MoveY(enemies, -1, yMax) == true) {
			move = 1;
		}
		break;
	case KEY_RIGHT:
		if (entity->MoveX(enemies, 1, xMax) == true) {
			move = 1;
		}
		break;
	case KEY_LEFT:
		if (entity->MoveX(enemies, -1, xMax) == true) {
			move = 1;
		}
		break;
	default:
		move = -1;
		break;
	}

	return move;
}

int InputManager::AskInput(TextManager& actionText, std::string msg) {
	int input;
	int action;

	do {
		system("cls");
		actionText.CenterText(msg);
		actionText.PrintAllBoxes();

		input = _getch();

		action = actionText.SelectBox(input);

	} while (input != KEY_ENTER);

	return action;
}

int InputManager::AskInput(TextManager& actionText, EntitiesManager& manager, std::string msg, int turn) {
	int input;
	int action;

	do {
		system("cls");
		actionText.CenterText("-- Tour " + std::to_string(turn) + " --");
		manager.RenderAll();

		actionText.CenterText(msg);
		actionText.PrintAllBoxes();

		input = _getch();

		action = actionText.SelectBox(input);

	} while (input != KEY_ENTER);

	return action;
}

int InputManager::AskInput(TextManager& actionText, TextManager& enemiesText, EntitiesManager& manager, std::string msg, int turn) {
	int input;
	int action;

	do {
		system("cls");
		actionText.CenterText("-- Tour " + std::to_string(turn) + " --");
		manager.RenderAll();
		actionText.CenterText(msg);

		enemiesText.PrintAllBoxes();

		input = _getch();

		action = enemiesText.SelectBox(input);

	} while (input != KEY_ENTER);

	return action;
}

