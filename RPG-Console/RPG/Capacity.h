#pragma once
#include <string>
#include <Windows.h>
#include "EntitiesManager.h"

class Capacity
{
private:
	std::string capacityName;

	int cooldown;
	int capacityLevel;

	TextManager textManager;

	Utils utils;

public:
	Capacity(std::string name):
		capacityName(name), cooldown(0), capacityLevel(1) {}

	std::string GetName();

	void DecreaseCooldown();

	bool UseCapacity(Entity* user, Entity* target, std::vector<Entity*>& group);

	bool Thunderbolt(Entity* user, Entity* target);
	bool FrostLink(Entity* user, Entity* target);
	bool Rain(std::vector<Entity*>& group);
	bool Glare(Entity* target);
	bool Rainbow(std::vector<Entity*>& group);

	bool Kick(Entity* user, Entity* target);
};

