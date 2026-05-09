#include "EntitiesManager.h"

Entity* EntitiesManager::GetHero(int index) {
	return heroes[index];
}

Entity* EntitiesManager::GetEnemy(int index) {
	return enemies[index];
}

Entity* EntitiesManager::GetEntity(int index) {
	return allEntities[index];
}

int EntitiesManager::GetHeroesNb() {
	return heroes.size();
}

int EntitiesManager::GetEnemiesNb() {
	return enemies.size();
}

int EntitiesManager::GetEntitiesNb() {
	return allEntities.size();
}

std::vector<Entity*>& EntitiesManager::GetAllEntities() {
	return allEntities;
}

std::vector<Entity*>& EntitiesManager::GetEnemies() {
	return enemies;
}

void EntitiesManager::AddHero(Entity* entity) {

	heroes.push_back(entity);
}

void EntitiesManager::AddEnemy(Entity* entity) {
	enemies.push_back(entity);
}

void EntitiesManager::RemoveEntity(int index, std::vector<Entity*>& entities) {
	entities.erase(entities.begin() + index);
}

bool EntitiesManager::HeroIsOnCell(const int y, const int x) const {
	for (const auto& hero : heroes) {
		if (y == hero->posY && x == hero->posX) {
			return true;
		}
	}

	return false;
}

bool EntitiesManager::EnemyIsOnCell(const int y, const int x) const {
	for (const auto& enemy : enemies) {
		if (y == enemy->posY && x == enemy->posX) {
			return true;
		}
	}

	return false;
}

void EntitiesManager::HeroesGainXp(int value) {
	for (auto& hero : heroes) {
		hero->GainXp(value);
	}
}

int EntitiesManager::EnemiesTotalXp() {
	int xp = 0;

	for (auto& enemy : enemies) {
		xp += enemy->GetXpValue();
	}

	return xp;
}

void EntitiesManager::Swap(Entity** px, Entity** py) {
	Entity* intermed = *px;
	*px = *py;
	*py = intermed;
}

void EntitiesManager::SortVector(std::vector<Entity*>& tab) {
	for (int i = 0; i < tab.size(); i++) {
		for (int j = i; j < tab.size(); j++) {
			if (tab[j]->GetSpeed() > tab[i]->GetSpeed()) {
				Swap(&tab[j], &tab[i]);
			}
		}
	}
}

void EntitiesManager::RenderAll() {
	int i = 1;

	std::cout << "\033[1;32m" << "Votre equipe : " << "\033[0m" << std::endl;
	for (int i = 0; i < allEntities.size(); ++i) {
		if (allEntities[i]->IsHero()) {
			std::cout << i << ". ";
			allEntities[i]->Display();
			
		}
	}
	std::cout << std::endl;
	std::cout << "\033[1;35m" << "Horde ennemi : " << "\033[0m" << std::endl;
	for (int i = 0; i < allEntities.size(); ++i) {
		if (allEntities[i]->IsHero() == false) {
			std::cout << i << ". ";
			allEntities[i]->Display();
		}
	}
	std::cout << std::endl;
}

void EntitiesManager::UpdateAll() {
	int i = 0;

	allEntities.clear();

	for (auto hero : heroes) {
		if (hero->IsDead()) {
			heroes.erase(heroes.begin() + i);
			delete hero;
		}
		else {
			++i;
		}
	}

	i = 0;

	for (auto enemy : enemies) {
		if (enemy->IsDead()) {
			HeroesGainXp(enemy->GetXpValue());
			enemies.erase(enemies.begin() + i);
			delete enemy;
		}
		else {
			++i;
		}
	}

	for (auto entity : allEntities) {
		if (entity->IsDead()) {
			allEntities.erase(enemies.begin() + i);
		}
		else {
			++i;
		}
	}

	SortVector(heroes);
	SortVector(enemies);

	allEntities.insert(allEntities.end(), heroes.begin(), heroes.end());
	allEntities.insert(allEntities.end(), enemies.begin(), enemies.end());
	
	SortVector(allEntities);
}

void EntitiesManager::Clear() {
	for (int i = 0; i < allEntities.size(); ++i) {
		delete allEntities[i];
		RemoveEntity(i, allEntities);
	}
}