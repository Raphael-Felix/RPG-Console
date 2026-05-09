#pragma once
class Cell
{
private:
	bool isWall = false;
	bool isOccupied = false;
	bool isRevealed = false;
public:
	bool IsWall();
	bool IsOccupied();
	bool IsRevealed();

	void Reveal();
	void Hide();
	void BuildWall();
};

