#pragma once
#include "Entity.h"

class EntitiesManager
{
private:
	std::vector<Entity*> heroes;
	std::vector<Entity*> enemies;

	std::vector<Entity*> allEntities;

	Utils utils;

public:
	Entity* GetHero(int index);
	Entity* GetEnemy(int index);
	Entity* GetEntity(int index);

	int GetHeroesNb();
	int GetEnemiesNb();
	int GetEntitiesNb();

	std::vector<Entity*>& GetAllEntities();
	std::vector<Entity*>& GetEnemies();

	void AddHero(Entity* entity);

	void AddEnemy(Entity* entity);

	void RemoveEntity(int index, std::vector<Entity*>& entities);

	bool HeroIsOnCell(const int y, const int x) const;
	bool EnemyIsOnCell(const int y, const int x) const;

	void HeroesGainXp(int value);
	int EnemiesTotalXp();

	void Swap(Entity** px, Entity** py);

	void SortVector(std::vector<Entity*>& tab);

	void RenderAll();
	void UpdateAll();

	void Clear();
};

