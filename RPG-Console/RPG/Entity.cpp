#include "Entity.h"

std::string Entity::GetName() const {
	return name;
}

int Entity::GetSpeed() const {
	return speed;
}

int Entity::GetXpValue() {
	return 0;
}

void Entity::GainXp(int value) {

}

int Entity::GetLevel() {
	return 0;
}

int Entity::GetStrength() {
	return strength;
}

int Entity::GetPosY() {
	return posY;
}

int Entity::GetPosX() {
	return posX;
}

void Entity::UpgradeStats() {

}

int Entity::GetCapacitiesNb() {
	return 0;
}

std::string Entity::GetCapacityName(int index) {
	return "";
}

TextManager& Entity::GetCapacityText() {
	TextManager textManager;
	return textManager;
}

void Entity::UpdateCapacities() {

}

void Entity::DecreaseCooldown() {

}

bool Entity::UseCapacity(int index, Entity* user, Entity* target, std::vector<Entity*>& group) {
	return false;
}

bool Entity::Attack(Entity* target) const {
	int touch = rand() % 100;

	if (touch <= precision) {
		target->TakeDamage(strength);
		return true;
	}

	return false;
}

bool Entity::Attack(Entity* target, int multiplier, bool forcedTouch) const {
	int touch = forcedTouch;
	if (forcedTouch == false) {
		touch = rand() % 100;
	}
	

	if (forcedTouch <= precision) {
		target->TakeDamage(strength * multiplier);
		return true;
	}

	return false;
}

void Entity::TakeDamage(int dmg) {
	health = utils.Max(0, health - dmg);
}

void Entity::Heal(int val) {
	health = utils.Min(maxHealth, health + val);
}

void Entity::ChangePrecision(int val) {
	precision -= val;
}

bool Entity::IsHero() const {
	return playable;
}

bool Entity::IsDead() const {
	return health == 0;
}

void Entity::Display() const {
	std::cout << name << " : " << health << "pv." << std::endl;
}

bool Entity::MoveY(std::vector<Entity*>& enemies, int direction, int yMax) {
	if (direction == -1) {
		if (posY + 1 < yMax)
			for (auto enemy : enemies) {
				if (posY + 1 == enemy->GetPosY() && posX == enemy->GetPosX()) {
					return true;
				}
			}
			posY += 1;
			return false;
	}
	else if (direction == 1) {
		if (posY - 1 >= 0)
			for (auto enemy : enemies) {
				if (posY - 1 == enemy->GetPosY() && posX == enemy->GetPosX()) {
					return true;
				}
			}
			posY -= 1;
			return false;
	}
}

bool Entity::MoveX(std::vector<Entity*>& enemies, int direction, int xMax) {
	if (direction == 1) {
		if (posX + 1 < xMax)
			for (auto enemy : enemies) {
				if (posX + 1 == enemy->GetPosX() && posY == enemy->GetPosY()) {
					return true;
				}
			}
			posX += 1;
			return false;
	}
	else if (direction == -1) {
		if (posX - 1 >= 0)
			for (auto enemy : enemies) {
				if (posX - 1 == enemy->GetPosX() && posY == enemy->GetPosY()) {
					return true;
				}
			}
		posX -= 1;
		return false;
	}
}