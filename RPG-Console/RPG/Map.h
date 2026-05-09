#pragma once
#include <iostream>
#include "Utils.h"
#include "EntitiesManager.h"
#include "Cell.h"

class Map
{
private:
	int rowNb;
	int colNb;

	Cell** cells;

	Utils utils;
public:

	void Initialize(int mapNb);

	int GetRowNb();
	int GetColNb();

	void RefreshMap(EntitiesManager* entitiesManager);

	~Map() {}
};

