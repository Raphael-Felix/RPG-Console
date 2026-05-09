#include "TextManager.h"

const char KEY_UP = 'H';
const char KEY_DOWN = 'P';

void PrintCharacters(char character, int nb) {
	for (int i = 0; i < nb; ++i) {
		std::cout << character;
	}
}

void TextManager::CenterText(std::string msg) const {
	PrintCharacters(' ', 60 - (msg.size() / 2));
	std::cout << msg << std::endl;
}

void TextManager::CenterText(std::string msg, bool backgroundColor) const {
	PrintCharacters(' ', 60 - (msg.size() / 2));
	
	std::cout << msg[0] << msg[1];
	msg.erase(msg.begin());
	msg.erase(msg.begin());
	if (backgroundColor) {
		std::cout << "\033[1;44m";
	}
	while (msg.length() > 2) {
		std::cout << msg[0];
		msg.erase(msg.begin());
	}
	std::cout << "\033[0m";

	std::cout << msg << std::endl;
}

void TextManager::AddBox(std::string msg) {
	TextBoxes box;
	box.SetText(msg);

	textBoxes.push_back(box);
}

void TextManager::AddBox(std::string msg, bool selected) {
	TextBoxes box;
	box.SetText(msg);

	box.EnableSelected();

	textBoxes.push_back(box);
}

void TextManager::RemoveBox(int index) {
	textBoxes.erase(textBoxes.begin() + index);
}

void TextManager::PrintAllBoxes() {
	for (auto& box : textBoxes) {
		CenterText(box.GetBorders(), false);
		if (box.IsSelected()) {
			CenterText(box.GetText(), true);
		}
		else {
			CenterText(box.GetText());
		}
		CenterText(box.GetBorders(), false);
	}
}

void TextManager::UpdateBoxes() {
	for (auto& box : textBoxes) {
		box.UpdateBox();
	}
}

int TextManager::SelectBox(char input) {
	switch (input) {
	case KEY_UP:
		if (selectedBox - 1 >= 0) {
			selectedBox -= 1;
			textBoxes[selectedBox + 1].EnableSelected();
		}
		break;
	case KEY_DOWN:
		if (selectedBox + 1 < textBoxes.size()) {
			selectedBox += 1;
			textBoxes[selectedBox - 1].EnableSelected();
		}
		break;
	}

	if (textBoxes[selectedBox].IsSelected() == false) {
		textBoxes[selectedBox].EnableSelected();
	}

	return selectedBox;
}

int TextManager::GetBoxesNumber() {
	return textBoxes.size();
}

void TextManager::Clear() {
	for (int i = 0; i < textBoxes.size();) {
		RemoveBox(i);
	}
	selectedBox = 0;
}