#include "TurnManager.h"

void TurnManager::StartCombat() {
	turn = 1;
	actionText.AddBox("Competences", true);
	actionText.AddBox("Fuir");
}

bool TurnManager::PlayCombat(EntitiesManager& manager) {
	int target;
	int capacityIndex;
	int input;
	int action;
	bool play = true;

	int toGainXp = manager.EnemiesTotalXp();

	TextManager enemiesText;

	
	// Play combat while enemies are alive and heroes are alive.
	while (manager.GetEnemiesNb() > 0 && manager.GetHeroesNb() > 0 && play) {

		//Play Round (turn of every entities)
		for (int i = 0; i < manager.GetEntitiesNb(); ++i) {

			// Preparation of the boxes (to get the target of the player)
			enemiesText.Clear();
			for (int i = 0; i < manager.GetEntitiesNb(); ++i) {
				Entity* entity = manager.GetEntity(i);

				if (manager.GetEntity(i)->IsHero()) {
					continue;
				}

				if (enemiesText.GetBoxesNumber() == 0) {
					enemiesText.AddBox(entity->GetName(), true);
				}
				else {
					enemiesText.AddBox(entity->GetName());
				}

			}

			system("cls");
			//Hero turn
			if (manager.GetEntity(i)->IsHero()) {

				if (manager.GetEnemiesNb() == 0) {
					continue;
				}

				std::string turnAnnouncement = "C'est le tour de ";
				turnAnnouncement.append(manager.GetEntity(i)->GetName());

				action = inputManager.AskInput(actionText, manager, turnAnnouncement, turn);

				std::string text = manager.GetEntity(i)->GetName();

				switch (action) {
				case 0:
					capacityIndex = inputManager.AskInput(manager.GetEntity(i)->GetCapacityText(), manager, "Choisissez une competence", turn);

					target = inputManager.AskInput(actionText, enemiesText, manager, "Choisissez un ennemi", turn);
					
					if (manager.GetEntity(i)->UseCapacity(capacityIndex, manager.GetEntity(i), manager.GetEnemy(target), manager.GetAllEntities())) {
						text.append(" utilise ");
						text.append(manager.GetEntity(i)->GetCapacityName(capacityIndex));
						text.append(" sur ");
						text.append(manager.GetEnemy(target)->GetName());
					}
					else {
						text.append(" rate ");
						text.append(manager.GetEntity(i)->GetCapacityName(capacityIndex));
					}


					system("cls");
					actionText.CenterText("-- Tour " + std::to_string(turn) + " --");

					actionText.CenterText(text);
					break;
				case 1:
					int succeed = rand() % (100 / (manager.GetEnemiesNb() / 2));
					if (succeed > 25) {
						actionText.CenterText("Vous prendrez la fuite a la fin du tour.");
						Sleep(1500);
						play = false;
					}
					else {
						actionText.CenterText("Vous n'arrivez pas a prendre la fuite...");
						Sleep(1500);
					}
					system("cls");
					actionText.CenterText("-- Tour " + std::to_string(turn) + " --");
					break;
				}
				manager.GetEntity(i)->DecreaseCooldown();
			}
			//Enemy turn
			else if (manager.GetHeroesNb() > 0) {
				actionText.CenterText("-- Tour " + std::to_string(turn) + " --");
				target = rand() % manager.GetHeroesNb();

				std::string text = manager.GetEntity(i)->GetName();

				if (manager.GetEntity(i)->Attack(manager.GetHero(target))) {
					text.append(" attaque ");
					text.append(manager.GetHero(target)->GetName());
				}
				else {
					text.append(" rate son attaque.");
				}

				actionText.CenterText(text);
			}
			else {
				break;
			}

			manager.RenderAll();

			manager.UpdateAll();

			Sleep(1750);
		}

		turn++;
	}

	actionText.Clear();
	enemiesText.Clear();
 
	return manager.GetEnemiesNb() == 0;
}