#include "PmergeMe.hpp"
#include <iostream>
#include <sstream>

int main(int argc, char **argv)
{
	if (argc <= 1)
	{
		std::cerr << "Usage: " << argv[0] << " <sequence of numbers devided by space>" << std::endl;
		return 1;
	}
	std::ostringstream oss;
	for (int i = 1; i < argc; ++i)
	{
		if (i != 1)
			oss << " ";
		oss << argv[i];
	}
	std::string numbers = oss.str();
	PmergeMe pmerge(numbers);
	return 0;
}