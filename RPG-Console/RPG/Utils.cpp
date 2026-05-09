#include "Utils.h"

int Utils::Max(int a, int b) {
	if (a > b) {
		return a;
	}
	else {
		return b;
	}
}

int Utils::Min(int a, int b) {
	if (a < b) {
		return a;
	}
	else {
		return b;
	}
}

int Utils::AskInt(const char* msg, int min, int max) {
	int nb;

	do {
		std::cout << msg << std::endl;
		std::cin >> nb;
	} while (nb < min || nb > max);

	return nb;
}

std::string Utils::AskString(const char* msg) {
	std::string answer;

	std::cout << msg << std::endl;
	std::cin >> answer;

	return answer;
}