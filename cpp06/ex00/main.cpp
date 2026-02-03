/* --- main.cpp: test harness for ScalarConverter --- */

#include "ScalarConverter.h"
#include <iostream>
#include <vector>

int main()
{
	const char *raw_tests[] = {
		// chars
		"a",
		"'Z'",
		"'", // invalid (single-quote-only string)
		// ints
		"0",
		"42",
		"-42",
		"2147483647", // INT_MAX
		"2147483648", // overflow for 32-bit int
		// floats
		"4.2f",
		"-0.0f",
		"3.14159f",
		// doubles
		"3.1415926535",
		"2.0",
		// special
		"nan",
		"nanf",
		"+inf",
		"-inff",
		// invalid strings
		"hello",
		"123abc",
		// hex float (if supported)
		"0x1.5p+2",
	};

	const std::size_t n_tests = sizeof(raw_tests) / sizeof(raw_tests[0]);
	std::vector<std::string> tests(raw_tests, raw_tests + n_tests);

	for (std::size_t i = 0; i < tests.size(); ++i)
	{
		std::cout << "Test[" << i << "]: '" << tests[i] << "'" << std::endl;
		ScalarConverter::scalarConvert(tests[i]);
		std::cout << "---------------------------" << std::endl;
	}

	return 0;
}
