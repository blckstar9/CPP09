#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange
{
public:
	explicit BitcoinExchange(const std::string &databasePath = "data.csv");
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange &operator=(const BitcoinExchange &other);
	~BitcoinExchange();

	void processFile(const std::string &inputPath) const;

private:
	std::map<std::string, double> _rates;

	void loadDatabase(const std::string &databasePath);
};

#endif
