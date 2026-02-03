/* --- ScalarConverter.h --- */

/* ------------------------------------------
Author: undefined
Date: 10/20/2025
------------------------------------------ */

#ifndef SCALARCONVERTER_H
#define SCALARCONVERTER_H

#include <string>

class ScalarConverter
{

private:
	ScalarConverter();
	ScalarConverter(const ScalarConverter &obj);
	ScalarConverter &operator=(const ScalarConverter &obj);	
	~ScalarConverter();
	static void convertChar(double value);
	static void convertInt(double value);
	static void convertFloat(double value);
	static void convertDouble(double value);
	

public:
	static void scalarConvert (const std::string &literal);

};

#endif // SCALARCONVERTER_H
