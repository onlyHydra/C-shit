/* --- ScalarConverter.cpp --- */

/* ------------------------------------------
author: undefined
date: 10/20/2025
------------------------------------------ */

#include "ScalarConverter.h"
#include <iostream>
#include <cstdlib>
#include <cerrno>
#include <cmath>
#include <limits>
#include <iomanip>
#include <cctype>

void ScalarConverter::scalarConvert(const std::string &literal)
{
	double rawvalue = 0.0;
	const std::string &s = literal;

	if (s.size() == 1 && !std::isdigit(static_cast<unsigned char>(s[0])))
	{
		rawvalue = static_cast<double>(s[0]);
		convertChar(rawvalue);
		convertInt(rawvalue);
		convertFloat(rawvalue);
		convertDouble(rawvalue);
		return;
	}

	if (s.size() == 3 && s[0] == '\'' && s[2] == '\'')
	{
		rawvalue = static_cast<double>(s[1]);
		convertChar(rawvalue);
		convertInt(rawvalue);
		convertFloat(rawvalue);
		convertDouble(rawvalue);
		return;
	}

	std::string toParse = s;
	if (toParse.size() > 1 && (toParse[toParse.size() - 1] == 'f' || toParse[toParse.size() - 1] == 'F'))
	{
		toParse = toParse.substr(0, toParse.size() - 1);
	}

	std::string lower = toParse;
	for (std::size_t i = 0; i < lower.size(); ++i)
		lower[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(lower[i])));

	if (lower == "nan")
	{
		rawvalue = std::numeric_limits<double>::quiet_NaN();
		convertChar(rawvalue);
		convertInt(rawvalue);
		convertFloat(rawvalue);
		convertDouble(rawvalue);
		return;
	}
	if (lower == "inf" || lower == "+inf")
	{
		rawvalue = std::numeric_limits<double>::infinity();
		convertChar(rawvalue);
		convertInt(rawvalue);
		convertFloat(rawvalue);
		convertDouble(rawvalue);
		return;
	}
	if (lower == "-inf")
	{
		rawvalue = -std::numeric_limits<double>::infinity();
		convertChar(rawvalue);
		convertInt(rawvalue);
		convertFloat(rawvalue);
		convertDouble(rawvalue);
		return;
	}

	char *endptr = NULL;
	errno = 0;
	rawvalue = std::strtod(toParse.c_str(), &endptr);

	if (endptr == toParse.c_str() || *endptr != '\0')
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
		return;
	}

	convertChar(rawvalue);
	convertInt(rawvalue);
	convertFloat(rawvalue);
	convertDouble(rawvalue);
}

void ScalarConverter::convertChar(double value)
{
	std::cout << "char: ";
	if (std::isnan(value) || std::isinf(value) || value < static_cast<double>(std::numeric_limits<char>::min()) || value > static_cast<double>(std::numeric_limits<char>::max()))
	{
		std::cout << "impossible" << std::endl;
		return;
	}
	char c = static_cast<char>(value);
	if (!std::isprint(static_cast<unsigned char>(c)))
	{
		std::cout << "Non displayable" << std::endl;
		return;
	}
	std::cout << '\'' << c << '\''<< std::endl;
}

void ScalarConverter::convertInt(double value)
{
	std::cout << "int: ";
	if (std::isnan(value) || std::isinf(value) || value < static_cast<double>(std::numeric_limits<int>::min()) || value > static_cast<double>(std::numeric_limits<int>::max()))
	{
		std::cout << "impossible" << std::endl;
		return;
	}
	int i = static_cast<int>(value);
	std::cout << i << std::endl;
}

void ScalarConverter::convertFloat(double value)
{
	std::cout << "float: ";
	float f = static_cast<float>(value);
	if (std::isnan(f))
	{
		std::cout << "nanf" << std::endl;
		return;
	}
	if (std::isinf(f))
	{
		if (f < 0)
			std::cout << "-inff" << std::endl;
		else
			std::cout << "+inff" << std::endl;
		return;
	}

	std::ios::fmtflags oldFlags = std::cout.flags();
	std::streamsize oldPrec = std::cout.precision();
	std::cout << std::fixed;
	if (std::floor(f) == f)
		std::cout << std::setprecision(1) << f << 'f' << std::endl;
	else
		std::cout << std::setprecision(6) << f << 'f' << std::endl;
	std::cout.flags(oldFlags);
	std::cout.precision(oldPrec);
}

void ScalarConverter::convertDouble(double value)
{
	std::cout << "double: ";
	if (std::isnan(value))
	{
		std::cout << "nan" << std::endl;
		return;
	}
	if (std::isinf(value))
	{
		if (value < 0)
			std::cout << "-inf" << std::endl;
		else
			std::cout << "+inf" << std::endl;
		return;
	}

	std::ios::fmtflags oldFlags = std::cout.flags();
	std::streamsize oldPrec = std::cout.precision();
	std::cout << std::fixed;
	if (std::floor(value) == value)
		std::cout << std::setprecision(1) << value << std::endl;
	else
		std::cout << std::setprecision(6) << value << std::endl;
	std::cout.flags(oldFlags);
	std::cout.precision(oldPrec);
}