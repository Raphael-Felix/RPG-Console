#include "Game.h"

int main() {
	Game game;

	game.Initialize();
	game.Loop();
	game.Shutdown();

	return 0;
}