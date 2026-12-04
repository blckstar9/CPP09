#include "BitcoinExchange.hpp"

#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <iomanip>

namespace
{
	std::string trim(const std::string &text)
	{
		std::string::size_type first = text.find_first_not_of(" \t\r\n");

		if (first == std::string::npos)
			return "";
		std::string::size_type last = text.find_last_not_of(" \t\r\n");
		return text.substr(first, last - first + 1);
	}

	bool isLeapYear(int year)
	{
		return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
	}

	bool isDate(const std::string &date)
	{
		if (date.length() != 10 || date[4] != '-' || date[7] != '-')
			return false;
		for (std::string::size_type i = 0; i < date.length(); ++i)
		{
			if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9'))
				return false;
		}

		int year = std::atoi(date.substr(0, 4).c_str());
		int month = std::atoi(date.substr(5, 2).c_str());
		int day = std::atoi(date.substr(8, 2).c_str());
		static const int daysInMonth[] = {
			31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
		};

		if (year == 0 || month < 1 || month > 12)
			return false;
		int maxDay = daysInMonth[month - 1];
		if (month == 2 && isLeapYear(year))
			maxDay = 29;
		return day >= 1 && day <= maxDay;
	}

	bool isDecimalNumber(const std::string &text)
	{
		std::string::size_type i = 0;
		if (i < text.length() && (text[i] == '+' || text[i] == '-'))
			++i;

		bool hasDigit = false;
		while (i < text.length() && text[i] >= '0' && text[i] <= '9')
		{
			hasDigit = true;
			++i;
		}
		if (i < text.length() && text[i] == '.')
		{
			++i;
			while (i < text.length() && text[i] >= '0' && text[i] <= '9')
			{
				hasDigit = true;
				++i;
			}
		}
		if (!hasDigit)
			return false;

		if (i < text.length() && (text[i] == 'e' || text[i] == 'E'))
		{
			++i;
			if (i < text.length() && (text[i] == '+' || text[i] == '-'))
				++i;
			std::string::size_type exponentStart = i;
			while (i < text.length() && text[i] >= '0' && text[i] <= '9')
				++i;
			if (i == exponentStart)
				return false;
		}
		return i == text.length();
	}

	bool parseNumber(const std::string &text, double &number)
	{
		if (!isDecimalNumber(text))
			return false;

		char *end = NULL;
		errno = 0;
		number = std::strtod(text.c_str(), &end);
		return end != text.c_str() && *end == '\0' && number == number;
	}

	void printBadInput(const std::string &line)
	{
		std::cout << "Error: bad input => " << line << '\n';
	}
}

BitcoinExchange::BitcoinExchange(const std::string &databasePath)
{
	loadDatabase(databasePath);
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
	: _rates(other._rates)
{
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_rates = other._rates;
	return *this;
}

BitcoinExchange::~BitcoinExchange()
{
}

void BitcoinExchange::loadDatabase(const std::string &databasePath)
{
	std::ifstream database(databasePath.c_str());
	if (!database.is_open())
		throw std::runtime_error("Error: could not open database file.");

	std::string line;
	bool foundRate = false;
	bool firstNonEmptyLine = true;
	while (std::getline(database, line))
	{
		line = trim(line);
		if (line.empty())
			continue;
		if (firstNonEmptyLine && line == "date,exchange_rate")
		{
			firstNonEmptyLine = false;
			continue;
		}
		firstNonEmptyLine = false;

		std::string::size_type comma = line.find(',');
		if (comma == std::string::npos || line.find(',', comma + 1) != std::string::npos)
			throw std::runtime_error("Error: invalid database file.");

		std::string date = trim(line.substr(0, comma));
		std::string valueText = trim(line.substr(comma + 1));
		double rate = 0.0;
		if (!isDate(date) || !parseNumber(valueText, rate)
			|| errno == ERANGE || rate < 0.0)
			throw std::runtime_error("Error: invalid database file.");

		_rates[date] = rate;
		foundRate = true;
	}
	if (!foundRate)
		throw std::runtime_error("Error: invalid database file.");
}

void BitcoinExchange::processFile(const std::string &inputPath) const
{
	std::ifstream input(inputPath.c_str());
	if (!input.is_open())
	{
		std::cout << "Error: could not open file.\n";
		return;
	}

	std::string line;
	std::cout << std::setprecision(10);
	while (std::getline(input, line))
	{
		std::string originalLine = line;
		line = trim(line);
		if (line.empty() || line == "date | value")
			continue;

		std::string::size_type separator = line.find('|');
		if (separator == std::string::npos
			|| line.find('|', separator + 1) != std::string::npos)
		{
			printBadInput(originalLine);
			continue;
		}

		std::string date = trim(line.substr(0, separator));
		std::string valueText = trim(line.substr(separator + 1));
		double value = 0.0;
		if (!isDate(date) || !parseNumber(valueText, value))
		{
			printBadInput(originalLine);
			continue;
		}
		if (value < 0.0)
		{
			std::cout << "Error: not a positive number.\n";
			continue;
		}
		if (value > 1000.0)
		{
			std::cout << "Error: too large a number.\n";
			continue;
		}

		std::map<std::string, double>::const_iterator rate = _rates.upper_bound(date);
		if (rate == _rates.begin())
		{
			std::cout << "Error: no exchange rate available for date => "
				<< date << '\n';
			continue;
		}
		--rate;
		std::cout << date << " => " << value << " = " << value * rate->second << '\n';
	}
	if (input.bad())
        std::cerr << "Error: could not open file.\n";
}
