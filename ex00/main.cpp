#include "BitcoinExchange.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cout << "Error: could not open file.\n";
		return 1;
	}

	std::string databasePath = "data.csv";
	std::ifstream database(databasePath.c_str());
	if (!database.is_open())
		databasePath = "ex00/data.csv";

	try
	{
		BitcoinExchange exchange(databasePath);
		exchange.processFile(argv[1]);
	}
	catch (const std::exception &error)
	{
		std::cout << error.what() << '\n';
		return 1;
	}
	return 0;
}
