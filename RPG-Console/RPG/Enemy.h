#pragma once
#include <iostream>
#include "Entity.h"

class Enemy :
	public Entity
{
private:
	int xpValue;
	int goldValue;
public:
	Enemy(std::string n, int hp, int st, int preci, int ini, Races* ra, int x, int y):
		Entity(n, hp, st, preci, ini, 0, ra, x, y), xpValue(rand() % (st + ini + maxHealth / 2 + precision / 10 - level) + level), goldValue(rand() % (hp + level) * 2) {}

	int GetXpValue() override;
};

