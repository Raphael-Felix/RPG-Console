#include "Hero.h"

void Hero::Display() const {
	std::cout << race->GetRaceName() << " " << classe->ClassName() << " " << name << " : PV " << health << "/" << maxHealth <<", EXP " << xp << " / " << round(nextLvlXp) << std::endl;
}

int Hero::GetCapacitiesNb() {
	return classe->GetUnlockedCapacitiesNb();
}

std::string Hero::GetCapacityName(int index) {
	return classe->GetCapacityName(index);
}

TextManager& Hero::GetCapacityText() {
	return capacitiesText;
}

void Hero::UpdateCapacities() {
	classe->UpdateUnlockedCapacities(level);

	capacitiesText.Clear();

	for (int i = 0; i < classe->GetUnlockedCapacitiesNb(); ++i) {
		capacitiesText.AddBox(classe->GetCapacityName(i));
	}
}

bool Hero::UseCapacity(int index, Entity* user, Entity* target, std::vector<Entity*>& group) {
	return classe->UseCapacity(index, user, target, group);
}

void Hero::DecreaseCooldown() {
	classe->DecreaseCapacitiesCooldown();
}

int Hero::GetLevel() {
	return level;
}

void Hero::UpgradeStats() {
	strength += classe->GetStrengthMod();
	maxHealth += race->GetHpMod();
	precision += classe->GetPrecisionMod();
	speed += race->GetSpeedMod();
	health = maxHealth;
}

void Hero::GainXp(int value) {
	if (xp + value < nextLvlXp)
		xp += value;
	else {
		IncreaseLevel();
		xp = 0;
		nextLvlXp *= 1.7;
	}
}

void Hero::IncreaseLevel() {
	level += 1;
	UpgradeStats();
	UpdateCapacities();

	std::string text = name;
	text.append(" est maintenant niveau ");
	text.append(std::to_string(level));
	text.append(" !");
	capacitiesText.CenterText(text);

	Sleep(2000);
}