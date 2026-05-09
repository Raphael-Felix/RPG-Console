#include "TextBoxes.h"

void TextBoxes::SetText(std::string txt) {
	text.append("| ");
	text.append(txt);
	text.append(" |");

	SetBorders(text);
}

void TextBoxes::SetBorders(std::string txt) {
	borders = "+";
	for (int i = 0; i < txt.length() - 2; ++i) {
		borders.append("-");
	}
	borders.append("+");

}

void TextBoxes::UpdateBox() {
	std::string txt = text;
	text = "";
	SetText(txt);
}

void TextBoxes::EnableSelected() {
	if (selected) {
		selected = false;
	}
	else {
		selected = true;
	}
}

std::string TextBoxes::GetText() const {
	return text;
}

std::string TextBoxes::GetBorders() const {
	return borders;
}

bool TextBoxes::IsSelected() {
	return selected;
}