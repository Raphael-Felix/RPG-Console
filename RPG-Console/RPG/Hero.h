#pragma once
#include <Windows.h>

#include "Classes.h"
#include "Inventory.h"

class Hero : 
	public Entity
{
private:
	Classes* classe;

	TextManager capacitiesText;

	Inventory inventory;

	int xp = 0;
	float nextLvlXp = 20;

public:
	Hero(std::string n, int hp, int st, int preci, int ini, Races* ra, Classes* cl):
		Entity(n, hp, st, 60 + preci, ini, 1, ra, 0, 0), classe(cl){}

	void Display() const override;

	int GetCapacitiesNb() override;
	std::string GetCapacityName(int index) override;
	TextManager& GetCapacityText() override;

	void UpdateCapacities() override;
	bool UseCapacity(int index, Entity* user, Entity* target, std::vector<Entity*>& group) override;

	void DecreaseCooldown();

	void UpgradeStats() override;

	int GetLevel() override;

	void GainXp(int value) override;
	void IncreaseLevel();
};

