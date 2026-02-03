#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <string>
#include <map>
#include <fstream>

class BitcoinExchange
{
public:
	enum ValueError
	{
		VAL_OK = 0,
		VAL_NEGATIVE,
		VAL_TOO_LARGE,
		VAL_BAD_FORMAT
	};

	BitcoinExchange();
	BitcoinExchange(const std::string &csvFilename);
	~BitcoinExchange();

	// load/parse DB CSV
	void parse(const std::string &filename);
	void parseDbCsv(std::ifstream &ifs_csv);

	// validators / parsers
	bool validateDate(const std::string &date) const;
	// parse numeric value string; returns ValueError and sets out on VAL_OK
	ValueError parseValue(const std::string &s, double &out) const;

	// lookup: exact date or closest earlier date
	// returns true and sets rate if available, false if no earlier date exists
	bool getRateOrClosestLower(const std::string &date, double &rate) const;

private:
	std::map<std::string, double> database;
	BitcoinExchange(const BitcoinExchange &obj);
	BitcoinExchange &operator=(const BitcoinExchange &obj);
};

#endif // BITCOINEXCHANGE_HPP