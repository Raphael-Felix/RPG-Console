#include "Cell.h"

bool Cell::IsWall() {
	return isWall;
}
bool Cell::IsOccupied() {
	return isOccupied;
}
bool Cell::IsRevealed() {
	return isRevealed;
}

void Cell::Reveal() {
	isRevealed = true;
}
void Cell::Hide() {
	isRevealed = false;
}
void Cell::BuildWall() {
	isWall = true;
}