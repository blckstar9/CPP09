#include "RPN.hpp"

#include <exception>
#include <iostream>

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Error\n";
		return 1;
	}

	try
	{
		RPN calculator;
		std::cout << calculator.evaluate(argv[1]) << '\n';
	}
	catch (const std::exception &error)
	{
		std::cerr << error.what() << '\n';
		return 1;
	}
	return 0;
}
