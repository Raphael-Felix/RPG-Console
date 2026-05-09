#include "Game.h"

//Convertion from int to classes.
Classes* IntToClas(int nb) {
	Classes* classe = new SunClass();

	switch (nb) {
	case 1:
		classe = new SunClass();
		break;
	case 2:
		classe = new RainClass();
		break;
	case 3:
		classe = new StormClass();
		break;
	case 4:
		classe = new RainbowClass();
		break;
	case 5:
		classe = new SnowClass();
		break;
	}

	return classe;
}
//Convertion from int to Races.
Races* IntToRace(int nb) {
	Races* race = new PonyRace();

	switch (nb) {
	case 1:
		race = new PonyRace();
		break;
	case 2:
		race = new HorseRace();
		break;
	case 3:
		race = new DonkeyRace();
		break;
	case 4:
		race = new UnicornRace();
		break;
	case 5:
		race = new ZebraRace();
		break;
	}

	return race;
}

//Initialization of the game.
void Game::Initialize() {
	std::cout << "=== Initialisation ===" << std::endl;

	srand(time(NULL));
	isRunning = true;
	fightsWon = 0;
	state = GameState::Menu;

	map = new Map();
	map->Initialize(0);
}

//Main Loop
void Game::Loop() {
	while (isRunning) {
		switch (state) {
		case GameState::Menu:
			ShowMenu();
			break;
		case GameState::Start:
			CharacterCreation();
			break;
		case GameState::Play:
			PrepareFight();
			PlayGame();
			break;
		case GameState::Fight:
			Fight();
			break;
		case GameState::FinalCombat:
			FinalCombat();
			break;
		case GameState::End:
			ShowEndGameMenu();
			break;
		case GameState::Defeat:
			ShowDefeatMenu();
			break;
		case GameState::Quit:
			isRunning = false;
			break;
		}
	}
}

// End of the game
void Game::Shutdown() {
	entitiesManager.Clear();
	textManager.Clear();
	delete map;

	system("cls");

	textManager.CenterText("Application fermee");
}

//Main menu
void Game::ShowMenu() {
	system("cls");

	int selection;

	std::cout << std::endl;

	textManager.AddBox("Nouvelle Partie", true);
	textManager.AddBox("Quitter");

	selection = inputManager.AskInput(textManager, "Bienvenu a Highquines !");

	if (selection == 0) {
		state = GameState::Start;
	}
	else if (selection == 1) {
		state = GameState::Quit;
	}

	textManager.Clear();
}

//Adds a character to the player's team.
void Game::CharacterCreation() {
	char input;
	std::string name;
	int choosedRace = 1;
	int choosedClass = 1;

	textManager.Clear();
	textManager.AddBox(" ");

	do {
		system("cls");
		textManager.CenterText("Choisissez un nom.");
		textManager.PrintAllBoxes();
		input = _getch();
		textManager.Clear();

		if (input >= 'A' && (input <= 'Z' || input >= 'a') && input <= 'z') {
			name += input;
		}
		else if (input == 8) {
			if (name.size() > 0)
				name.erase(name.begin() + name.size() - 1);
		}
		
		textManager.AddBox(name);
		
		
	} while (input != 13);

	// Choices
	textManager.Clear();
	textManager.AddBox("Soleil", true);
	textManager.AddBox("Pluie");
	textManager.AddBox("Orage");
	textManager.AddBox("Arc-en-ciel");
	textManager.AddBox("Neige");

	//Loop to get the player's choice.
	choosedClass = inputManager.AskInput(textManager, "Choisissez une classe") + 1;
	
	//Choices
	textManager.Clear();
	textManager.AddBox("Poney", true);
	textManager.AddBox("Cheval");
	textManager.AddBox("Ane");
	textManager.AddBox("Licorne");
	textManager.AddBox("Zebre");

	//Loop to get the player's choice.
	choosedRace = inputManager.AskInput(textManager, "Choisissez une race") + 1;

	Races* race = IntToRace(choosedRace);
	Classes* classe = IntToClas(choosedClass);

	Entity* hero = new Hero(name, 12 + race->GetHpMod(), classe->GetStrengthMod(), race->GetSpeedMod(), classe->GetPrecisionMod(), race, classe);

	hero->UpdateCapacities();

	entitiesManager.AddHero(hero);

	state = GameState::Play;
}

//Real start of the game (map <-> fight)
void Game::PlayGame() {
	char action;

	int move;

	bool onMap = true;

	while (onMap) {
		map->RefreshMap(&entitiesManager);

		move = inputManager.MoveOnMap(entitiesManager.GetEnemies(), entitiesManager.GetHero(0), map->GetRowNb(), map->GetColNb());

		if (move == 0) {
			continue;
		}
		else if (move == 1) {
			system("cls");
			textManager.CenterText("Que le combat commence !");
			Sleep(1000);
			state = GameState::Fight;
			onMap = false;
		}

	}
}

//Adds enemies on the map to the future fight.
void Game::PrepareFight() {
	const std::string randomNameArray[] = {"Marcakos", "Pavloos", "Pelaros", "Thomates", "Kadebius", "Sofrantes", "Menol", "Korasio", "Pegandros", "Athare", "Chionathe", "Myreris", 
										   "Nemine", "Katilla", "Kydaleia", "Basotis", "Dynusa", "Agathosyne", "Galene", "Deleina", "Sinantinos", "Sotanus", "Erymukas", "Seberus",
										   "Vasylus","Thomanos","Alampos","Zotolos","Morphisthus","Elandros"};
	int randomName;
	int randomEnemyNb = rand() % (3 + (fightsWon/3) - (fightsWon/5) - 1) + (fightsWon / 5) + 1;

	for (int i = 0; i < randomEnemyNb; ++i) {
		randomName = rand() % randomNameArray->size();

		// Random variables between max and min for the stats of the enemies and the number of enemies
		int randomHp = (rand() % (5 * (fightsWon / 2 + 1) - (3 + (fightsWon / 4)))) + (3 + (fightsWon / 4));
		int randomStrength = rand() % (2 + (fightsWon / 2) - 1) + 1;
		int randomPrecision = rand() % (40 + (fightsWon * 2) - 30) + 30;
		int randomSpeed = rand() % 3 + (fightsWon / 2);

		int randX = rand() % map->GetColNb();
		int randY = rand() % map->GetRowNb();

		entitiesManager.AddEnemy(new Enemy(randomNameArray[randomName], randomHp, randomStrength, randomPrecision, randomSpeed, new PonyRace, randX, randY));
	}

	entitiesManager.UpdateAll();
}

//Fight function
void Game::Fight() {
	entitiesManager.RenderAll();

	bool win;

	//Initialization of the combat
	turnManager.StartCombat();

	//Combat.
	win = turnManager.PlayCombat(entitiesManager);
	
	if (win) {
		std::cout << "Vous etes victorieux !" << std::endl;
		fightsWon += 1;
		Sleep(2000);
		state = GameState::Play;

		// Adds a new character to the team (or not).
		if (fightsWon % 5 == 0) {
			textManager.Clear();
			textManager.AddBox("Oui");
			textManager.AddBox("Non");

			int input = inputManager.AskInput(textManager, "Acceptez-vous qu'un equide rejoigne votre equipe ?");

			if (input == 0) {
				CharacterCreation();
			}

			textManager.Clear();
		}

		//Final boss.
		if (fightsWon == 12) {
			state = GameState::FinalCombat;
		}
	}
	else if (entitiesManager.GetHeroesNb() > 0) {
		state = GameState::Play;
	}
	else{
		
		state = GameState::Defeat;
	}


	
}

//Final Boss (Endgame)
void Game::FinalCombat() {
	entitiesManager.AddEnemy(new Enemy("Chef de raid", 175, 10, 75, 3, new UnicornRace, map->GetColNb() / 2, map->GetRowNb() / 2));

	entitiesManager.UpdateAll();

	system("cls");

	textManager.CenterText("Le chef de raid vient a votre rencontre...");
	Sleep(2500);
	textManager.CenterText("Vous allez devoir vous battre !");
	Sleep(2000);

	entitiesManager.RenderAll();

	bool win;

	turnManager.StartCombat();

	win = turnManager.PlayCombat(entitiesManager);

	if (win) {
		system("cls");
		textManager.CenterText("Vous avez parfaitement defendu le raid sur Highquines !");
		Sleep(2000);
		state = GameState::End;
	}
	else {
		system("cls");
		textManager.CenterText("Malgre tout vos efforts, le raid etait trop puissant pour vous...");
		Sleep(2000);
		state = GameState::Defeat;
	}
}

//Loose
void Game::ShowDefeatMenu() {
	system("cls");
	textManager.CenterText("Vous avez perdu le combat...");

	Sleep(2000);
	state = GameState::Quit;
}

//Win
void Game::ShowEndGameMenu() {
	textManager.CenterText("Merci d'avoir joue !");

	std::cout << std::endl;
	std::cout << std::endl;

	textManager.CenterText("Createur : Raphael FELIX");
	textManager.CenterText("Testeur : Thibaut Cuirana");

	Sleep(3000);
	std::cout << "Appuyez sur une touche pour quitter..." << std::endl;
	_getch();

	state = GameState::Quit;
}