#pragma once
#include "Utils.h"
#include "Races.h"
#include "TextManager.h"

class Entity
{
protected:
	std::string name;
	int maxHealth;
	int health;
	int strength;
	int precision;
	int speed;

	bool playable;

	int level = 1;

	Utils utils;

	Races* race;

public:
	int posX;
	int posY;

	Entity(std::string n, int hp, int st, int preci, int ini, bool play, Races* ra, int x, int y) :
		name(n), maxHealth(hp), health(hp), strength(st), precision(preci), speed(ini), playable(play), race(ra), posX(x), posY(y) {}

	std::string GetName() const;

	int GetSpeed() const;
	virtual int GetXpValue();
	virtual void GainXp(int value);
	virtual int GetLevel();
	int GetStrength();
	int GetPosY();
	int GetPosX();

	virtual int GetCapacitiesNb();
	virtual std::string GetCapacityName(int index);
	virtual TextManager& GetCapacityText();

	virtual void UpdateCapacities();
	virtual bool UseCapacity(int index, Entity* user, Entity* target, std::vector<Entity*>& group);

	virtual void DecreaseCooldown();

	virtual void UpgradeStats();

	bool MoveY(std::vector<Entity*>& enemies, int direction, int yMax);
	bool MoveX(std::vector<Entity*>& enemies, int direction, int xMax);

	bool Attack(Entity* target) const;
	bool Attack(Entity* target, int multiplier, bool forcedTouch) const;

	void TakeDamage(int dmg);

	void Heal(int val);

	void ChangePrecision(int val);

	bool IsHero() const;

	bool IsDead() const;

	virtual void Display() const;

	virtual ~Entity() {
		std::cout << name << " est mort." << std::endl;
	}
};

