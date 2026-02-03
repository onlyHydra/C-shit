#include "BitcoinExchange.hpp"

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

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

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cout << "Error: could not open file." << std::endl;
		return 1;
	}

	const char *inputPath = argv[1];
	std::ifstream ifs(inputPath);
	if (!ifs.is_open())
	{
		std::cout << "Error: could not open file." << std::endl;
		return 1;
	}

	BitcoinExchange be("data.csv");

	std::string line;
	if (!std::getline(ifs, line))
		return 0;

	if (trim(line) == "date | value")
	{
	}
	else
	{

		std::stringstream ss;
		ss << line << '\n';

		std::string stored = line;

		{
			std::string cur = stored;
			if (trim(cur).empty())
			{
			}
			else
			{
				size_t pipePos = cur.find('|');
				if (pipePos == std::string::npos)
				{
					std::cout << "Error: bad input => " << trim(cur) << std::endl;
				}
				else
				{
					std::string dateTok = trim(cur.substr(0, pipePos));
					std::string valTok = trim(cur.substr(pipePos + 1));
					if (!be.validateDate(dateTok))
					{
						std::cout << "Error: bad input => " << dateTok << std::endl;
					}
					else
					{
						double val;
						BitcoinExchange::ValueError err = be.parseValue(valTok, val);
						if (err == BitcoinExchange::VAL_NEGATIVE)
						{
							std::cout << "Error: not a positive number." << std::endl;
						}
						else if (err == BitcoinExchange::VAL_TOO_LARGE)
						{
							std::cout << "Error: too large a number." << std::endl;
						}
						else if (err != BitcoinExchange::VAL_OK)
						{
							std::cout << "Error: bad input => " << cur << std::endl;
						}
						else
						{
							double rate;
							if (!be.getRateOrClosestLower(dateTok, rate))
							{
								std::cout << "Error: no exchange rate available for date." << std::endl;
							}
							else
							{
								double result = val * rate;
								std::cout << dateTok << " => " << valTok << " = " << result << std::endl;
							}
						}
					}
				}
			}
		}
	}

	while (std::getline(ifs, line))
	{
		if (trim(line).empty())
			continue;

		size_t pipePos = line.find('|');
		if (pipePos == std::string::npos)
		{
			std::cout << "Error: bad input => " << trim(line) << std::endl;
			continue;
		}

		std::string dateTok = trim(line.substr(0, pipePos));
		std::string valTok = trim(line.substr(pipePos + 1));

		if (!be.validateDate(dateTok))
		{
			std::cout << "Error: bad input => " << dateTok << std::endl;
			continue;
		}

		double val;
		BitcoinExchange::ValueError err = be.parseValue(valTok, val);
		if (err == BitcoinExchange::VAL_NEGATIVE)
		{
			std::cout << "Error: not a positive number." << std::endl;
			continue;
		}
		else if (err == BitcoinExchange::VAL_TOO_LARGE)
		{
			std::cout << "Error: too large a number." << std::endl;
			continue;
		}
		else if (err != BitcoinExchange::VAL_OK)
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}

		double rate;
		if (!be.getRateOrClosestLower(dateTok, rate))
		{
			std::cout << "Error: no exchange rate available for date." << std::endl;
			continue;
		}

		double result = val * rate;
		std::cout << dateTok << " => " << valTok << " = " << result << std::endl;
	}

	return 0;
}