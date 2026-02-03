#include <iostream>
#include <string>

#include "Array.hpp"

int main()
{
	std::cout << "-- default constructor (empty) --" << std::endl;
	Array<int> a;
	std::cout << "size: " << a.size() << std::endl;
	try
	{
		a[0];
	}
	catch (const std::exception &e)
	{
		std::cout << "caught exception on empty access: " << e.what() << std::endl;
	}

	std::cout << std::endl
			  << "-- sized constructor (5 ints) --" << std::endl;
	Array<int> b(5);
	std::cout << "size: " << b.size() << std::endl;
	std::cout << "initial values (value-initialized):" << std::endl;
	for (unsigned int i = 0; i < b.size(); ++i)
		std::cout << b[i] << std::endl;

	for (unsigned int i = 0; i < b.size(); ++i)
		b[i] = i * 10;

	std::cout << "after assignment:" << std::endl;
	for (unsigned int i = 0; i < b.size(); ++i)
		std::cout << b[i] << std::endl;

	std::cout << std::endl
			  << "-- copy constructor (deep copy) --" << std::endl;
	Array<int> c(b);
	c[0] = 999;
	std::cout << "original b[0]: " << b[0] << "  copy c[0]: " << c[0] << std::endl;

	std::cout << std::endl
			  << "-- assignment operator (deep copy) --" << std::endl;
	Array<int> d;
	d = b;
	d[1] = 888;
	std::cout << "original b[1]: " << b[1] << "  assigned d[1]: " << d[1] << std::endl;

	std::cout << std::endl
			  << "-- out of bounds test --" << std::endl;
	try
	{
		std::cout << b[100] << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "caught exception: " << e.what() << std::endl;
	}

	std::cout << std::endl
			  << "-- const Array access --" << std::endl;
	const Array<int> e(b);
	for (unsigned int i = 0; i < e.size(); ++i)
		std::cout << e[i] << std::endl;

	std::cout << std::endl
			  << "-- std::string array test --" << std::endl;
	Array<std::string> s(2);
	s[0] = "hello";
	s[1] = "world";
	for (unsigned int i = 0; i < s.size(); ++i)
		std::cout << s[i] << std::endl;

	return 0;
}
