#include "PmergeMe.hpp"

#include <climits>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace
{
	bool parsePositiveInt(const char *text, int &value)
	{
		if (text == NULL || *text == '\0')
			return false;

		int parsed = 0;
		for (const char *current = text; *current != '\0'; ++current)
		{
			if (*current < '0' || *current > '9')
				return false;
			int digit = *current - '0';
			if (parsed > (INT_MAX - digit) / 10)
				return false;
			parsed = parsed * 10 + digit;
		}
		if (parsed == 0)
			return false;
		value = parsed;
		return true;
	}
}

int main(int argc, char **argv)
{
	if (argc < 2)
	{
		std::cerr << "Error\n";
		return 1;
	}

	try
	{
		std::vector<int> input;
		input.reserve(static_cast<std::size_t>(argc - 1));
		for (int i = 1; i < argc; ++i)
		{
			int value = 0;
			if (!parsePositiveInt(argv[i], value))
				throw std::runtime_error("Error");
			input.push_back(value);
		}

		PmergeMe sorter;
		sorter.process(input);
	}
	catch (const std::exception &error)
	{
		std::cerr << error.what() << '\n';
		return 1;
	}
	return 0;
}
