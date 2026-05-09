#pragma once
#include <string>
#include <vector>
#include "Capacity.h"

class Classes
{
protected:
	std::string className;

	//std::vector<Capacity*> capacities;
	std::vector<Capacity*> unlockedCapacities;

	int strengthMod;
	int precisionMod;

public:
	Classes(std::string name, int strength, int precision):
		className(name), strengthMod(strength), precisionMod(precision) {}

	std::string ClassName();
	
	void UpdateUnlockedCapacities(int level);

	void DecreaseCapacitiesCooldown();

	int GetUnlockedCapacitiesNb();
	std::string GetCapacityName(int index);

	int GetStrengthMod();
	int GetPrecisionMod();

	bool UseCapacity(int index, Entity* user, Entity* target, std::vector<Entity*>& group);
};

