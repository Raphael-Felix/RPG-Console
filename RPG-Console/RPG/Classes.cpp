#include "Classes.h"

std::string Classes::ClassName() {
	return className;
}

int Classes::GetStrengthMod() {
	return strengthMod;
}

int Classes::GetPrecisionMod() {
	return precisionMod;
}

void Classes::UpdateUnlockedCapacities(int level) {
	if (level == 1) {
		unlockedCapacities.push_back(new Capacity("Coup de sabot"));
	}
	else if (level == 2) {
		if (className == "solaire") {
			unlockedCapacities.push_back(new Capacity("Eblouissement"));
		}
		else if (className == "d'orage") {
			unlockedCapacities.push_back(new Capacity("Tonerre"));
		}
		else if (className == "de pluie") {
			unlockedCapacities.push_back(new Capacity("Pluie"));
		}
		else if (className == "arc-en-ciel") {
			unlockedCapacities.push_back(new Capacity("Arc-en-ciel"));
		}
		else if (className == "enneige") {
			unlockedCapacities.push_back(new Capacity("Lien de glace"));
		}
	}
}

void Classes::DecreaseCapacitiesCooldown() {
	for (auto capacity : unlockedCapacities) {
		capacity->DecreaseCooldown();
	}
}

int Classes::GetUnlockedCapacitiesNb() {
	return unlockedCapacities.size();
}

std::string Classes::GetCapacityName(int index) {
	return unlockedCapacities[index]->GetName();
}

bool Classes::UseCapacity(int index, Entity* user, Entity* target, std::vector<Entity*>& group) {
	return unlockedCapacities[index]->UseCapacity(user, target, group);
}