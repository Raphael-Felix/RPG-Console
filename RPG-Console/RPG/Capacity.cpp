#include "Capacity.h"

std::string Capacity::GetName() {
	return capacityName;
}

void Capacity::DecreaseCooldown() {
	if (cooldown - 1 >= 0) {
		cooldown -= 1;
	}
}

bool Capacity::UseCapacity(Entity* user, Entity* target, std::vector<Entity*>& group) {
	if (capacityName == "Tonerre") {
		return Thunderbolt(user, target);
	}
	else if (capacityName == "Lien de glace") {
		return FrostLink(user, target);
	}
	else if (capacityName == "Pluie") {
		return Rain(group);
	}
	else if (capacityName == "Eblouissement") {
		return Glare(target);
	}
	else if (capacityName == "Arc-en-ciel") {
		return Rainbow(group);
	}
	else if (capacityName == "Coup de sabot") {
		return Kick(user, target);
	}
	return true;
}

bool Capacity::Thunderbolt(Entity* user, Entity* target) {
	if (cooldown == 0) {
		user->Attack(target, 2 + capacityLevel, true);
		cooldown = 3;
		return true;
	}
	else {
		textManager.CenterText("Capacite en rechargement...");
		Sleep(1000);
		return false;
	}
}

bool Capacity::FrostLink(Entity* user, Entity* target) {
	if (cooldown == 0) {
		user->Attack(target, capacityLevel, true);
		user->Heal(capacityLevel);
		cooldown = 3;
		return true;
	}
	else {
		textManager.CenterText("Capacite en rechargement...");
		Sleep(1000);
		return false;
	}
}

// A changer pour que cela touche un groupe d'ennemies plutot qu'un seul ennemi.
bool Capacity::Rain(std::vector<Entity*>& group) {
	if (cooldown == 0) {
		for (int i = 0; i < group.size(); ++i) {
			group[i]->ChangePrecision(4 + capacityLevel * 2);
		}
		cooldown = 3;
		return true;
	}
	else {
		textManager.CenterText("Capacite en rechargement...");
		Sleep(1000);
		return false;
	}
}

bool Capacity::Glare(Entity* target) {
	if (cooldown == 0) {
		target->ChangePrecision(15 + capacityLevel * 2);
		cooldown = 2;
		return true;
	}
	else {
		textManager.CenterText("Capacite en rechargement...");
		Sleep(1000);
		return false;
	}
}

bool Capacity::Rainbow(std::vector<Entity*>& group) {
	if (cooldown == 0) {
		for (int i = 0; i < group.size(); ++i) {
			if (group[i]->IsHero()) {
				group[i]->Heal(capacityLevel * 3);
			}
		}
		cooldown = 2;
		return true;
	}
	else {
		textManager.CenterText("Capacite en rechargement...");
		Sleep(1000);
		return false;
	}
	
}

bool Capacity::Kick(Entity* user, Entity* target) {
	std::cout << "Kick" << std::endl;
	return user->Attack(target);
}