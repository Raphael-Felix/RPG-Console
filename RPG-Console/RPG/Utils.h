#pragma once
#include <iostream>
#include <string>
#include <vector>

class Utils
{
public:

	int Max(int a, int b);
	int Min(int a, int b);

	int AskInt(const char* msg, int min, int max);

	std::string AskString(const char* msg);
};

