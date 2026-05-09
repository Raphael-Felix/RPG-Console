#pragma once
#include "TextBoxes.h"
#include <conio.h>

#include <string>
#include <iostream>
#include <vector>

class TextManager
{
private:
	std::vector<TextBoxes> textBoxes;

	int selectedBox = 0;

public:
	void CenterText(std::string msg) const;
	void CenterText(std::string msg, bool backgroundColor) const;

	void AddBox(std::string msg);
	void AddBox(std::string msg, bool selected);
	void RemoveBox(int index);

	void PrintAllBoxes();

	void UpdateBoxes();

	int SelectBox(char input);
	int GetBoxesNumber();

	void Clear();
};

