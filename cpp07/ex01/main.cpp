#include <iostream>
#include <string>
#include "header.hpp"

template <typename T>
void print(const T &x)
{
	std::cout << x << std::endl;
}

template <typename T>
void increment(T &x)
{
	x += 1;
}

void shout(std::string &s)
{
	s += "!";
}

int main()
{
	std::cout << "-- int array test --" << std::endl;
	int ia[] = {0, 1, 2, 3, 4};
	size_t nia = sizeof(ia) / sizeof(ia[0]);

	std::cout << "before:" << std::endl;
	iter(ia, nia, print<int>);

	iter(ia, nia, increment<int>);

	std::cout << "after increment:" << std::endl;
	iter(ia, nia, print<int>);

	std::cout << std::endl
			  << "-- std::string array test --" << std::endl;
	std::string sa[] = {"hello", "world"};
	size_t nsa = sizeof(sa) / sizeof(sa[0]);

	std::cout << "before:" << std::endl;
	iter(sa, nsa, print<std::string>);

	iter(sa, nsa, shout);

	std::cout << "after shout:" << std::endl;
	iter(sa, nsa, print<std::string>);

	std::cout << std::endl
			  << "-- const int array test (prints only) --" << std::endl;
	const int cia[] = {42, 43, 44};
	size_t ncia = sizeof(cia) / sizeof(cia[0]);
	iter(cia, ncia, print<const int>);

	std::cout << std::endl
			  << "-- null pointer test (should do nothing) --" << std::endl;
	int *nullInt = (int *)0;
	iter(nullInt, 5, print<int>);

	return 0;
}
