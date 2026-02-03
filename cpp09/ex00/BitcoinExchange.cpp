#include "BitcoinExchange.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cerrno>
#include <cstring>
#include <cctype>
#include <iomanip>

static std::string trim(const std::string &s)
{
	size_t start = 0;
	while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
		++start;
	size_t end = s.size();
	while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
		--end;
	return s.substr(start, end - start);
}

static bool isLeapYear(int y)
{
	return (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
}

BitcoinExchange::BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const std::string &csvFilename)
{
	try
	{
		std::ifstream ifs(csvFilename.c_str(), std::ifstream::in);
		if (!ifs.is_open())
			throw std::runtime_error("CSV file can't be opened");
		parseDbCsv(ifs);
	}
	catch (std::runtime_error &e)
	{
		std::cerr << e.what() << std::endl;
	}
}

BitcoinExchange::~BitcoinExchange()
{
}

void BitcoinExchange::parse(const std::string &filename)
{
	try
	{
		std::ifstream ifs(filename.c_str(), std::ifstream::in);
		if (!ifs.is_open())
			throw std::runtime_error("CSV file can't be opened");
		parseDbCsv(ifs);
	}
	catch (std::runtime_error &e)
	{
		std::cerr << e.what() << std::endl;
	}
}

void BitcoinExchange::parseDbCsv(std::ifstream &ifs_csv)
{
	database.clear();

	std::string line;
	if (!std::getline(ifs_csv, line))
		throw std::runtime_error("Empty file");

	if (line != "date,exchange_rate")
		throw std::runtime_error("Bad header in CSV file");

	size_t lineno = 1;
	while (std::getline(ifs_csv, line))
	{
		++lineno;
		if (line.empty())
			continue;

		size_t pos = line.find(',');
		if (pos == std::string::npos)
		{
			std::cerr << "Warning: bad DB line " << lineno << " => " << line << std::endl;
			continue;
		}

		std::string date = trim(line.substr(0, pos));
		std::string value = trim(line.substr(pos + 1));

		if (!validateDate(date))
		{
			std::cerr << "Warning: bad DB date at line " << lineno << " => " << date << std::endl;
			continue;
		}

		char *endptr = NULL;
		errno = 0;
		double rate = strtod(value.c_str(), &endptr);
		if (endptr == value.c_str() || *endptr != '\0' || errno == ERANGE)
		{
			std::cerr << "Warning: bad DB rate at line " << lineno << " => " << value << std::endl;
			continue;
		}

		if (database.find(date) == database.end())
			database.insert(std::make_pair(date, rate));
	}
}

bool BitcoinExchange::validateDate(const std::string &date) const
{
	std::string t = trim(date);
	if (t != date)
		return false;

	if (date.size() != 10)
		return false;
	if (date[4] != '-' || date[7] != '-')
		return false;

	for (size_t i = 0; i < date.size(); ++i)
	{
		if (i == 4 || i == 7)
			continue;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (year < 0)
		return false;
	if (month < 1 || month > 12)
		return false;

	int mdays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (isLeapYear(year))
		mdays[1] = 29;
	if (day < 1 || day > mdays[month - 1])
		return false;

	return true;
}

BitcoinExchange::ValueError BitcoinExchange::parseValue(const std::string &s, double &out) const
{
	std::string t = trim(s);
	if (t.empty())
		return VAL_BAD_FORMAT;

	if (t[0] == '-')
		return VAL_NEGATIVE;
	if (t[0] == '+')
		return VAL_BAD_FORMAT;

	int dots = 0;
	for (size_t i = 0; i < t.size(); ++i)
	{
		if (t[i] == '.')
		{
			++dots;
			if (dots > 1)
				return VAL_BAD_FORMAT;
			if (i == 0 || i + 1 == t.size())
				return VAL_BAD_FORMAT;
			continue;
		}
		if (!std::isdigit(static_cast<unsigned char>(t[i])))
			return VAL_BAD_FORMAT;
	}

	char *endptr = NULL;
	errno = 0;
	double v = strtod(t.c_str(), &endptr);
	if (endptr == t.c_str() || *endptr != '\0' || errno == ERANGE)
		return VAL_BAD_FORMAT;

	if (v < 0.0)
		return VAL_NEGATIVE;
	if (v > 1000.0)
		return VAL_TOO_LARGE;

	out = v;
	return VAL_OK;
}

bool BitcoinExchange::getRateOrClosestLower(const std::string &date, double &rate) const
{
	if (database.empty())
		return false;
	std::map<std::string, double>::const_iterator it = database.lower_bound(date);
	if (it != database.end() && it->first == date)
	{
		rate = it->second;
		return true;
	}
	if (it == database.begin())
	{
		return false;
	}
	--it;
	rate = it->second;
	return true;
}
