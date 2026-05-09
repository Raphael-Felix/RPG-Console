#pragma once
#include <string>
#include <vector>

class Races
{
protected:
	std::string raceName;

	int hpMod;
	int speedMod;

public:
	Races(std::string name, int hp, int speed) :
		raceName(name), hpMod(hp), speedMod(speed) {}

	std::string GetRaceName();
	int GetHpMod();
	int GetSpeedMod();
};