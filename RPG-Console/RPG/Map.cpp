#include "Map.h"

const int Highquines[] = {12, 17};

int Map::GetRowNb() {
	return rowNb;
}

int Map::GetColNb() {
	return colNb;
}

void Map::Initialize(int mapNb) {
	switch (mapNb) {
	case 0:
		rowNb = Highquines[0];
		colNb = Highquines[1];

		//Start of an idea of a map (not finished)

		/*
		cells = (Cell**)malloc(sizeof(Cell*) * rowNb);

		if (cells == nullptr) {
			exit(1);
		}

		for (int row = 0; row < rowNb; ++row) {
			for (int col = 0; col < colNb; ++col) {
				cells[row] = (Cell*)malloc(sizeof(Cell) * colNb);
				if (cells[row] == nullptr) {
					exit(1);
				}
				if (row == 0 || col == 0 || row == rowNb - 1 || col == colNb - 1) {
					cells[row][col].BuildWall();
				}
			}
		}*/

		break;
	}
}

void Map::RefreshMap(EntitiesManager* entitiesManager) {
	system("cls");

	for (int row = 0; row < rowNb; ++row) {
		std::cout << "+";

		for (int col = 0; col < colNb; ++col) {
			std::cout << "------+";
		}

		std::cout << std::endl;

		std::cout << "|";

		for (int col = 0; col < colNb; ++col) {

			if (entitiesManager->HeroIsOnCell(row, col)) {
				cells[row][col];
				std::cout << "\033[1;32m" << " You  " << "\033[0m";
			}
			else if (entitiesManager->EnemyIsOnCell(row, col)) {
				std::cout << "\033[1;35m" << " Enem " << "\033[0m";
			}
			else {
				std::cout << "      ";
			}
			std::cout << "|";
		}

		std::cout << std::endl;
	}

	std::cout << "+";
	for (int col = 0; col < colNb; ++col) {
		std::cout << "------+";
	}

	std::cout << std::endl;
}

