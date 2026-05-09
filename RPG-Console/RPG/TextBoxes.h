#pragma once
#include <string>

class TextBoxes
{
private:
	std::string text;
	std::string borders;

	bool selected = false;
public:
	void SetText(std::string txt);
	void SetBorders(std::string txt);
	void EnableSelected();
	void UpdateBox();

	std::string GetText() const;
	std::string GetBorders() const;

	bool IsSelected();

	~TextBoxes() {}
};

