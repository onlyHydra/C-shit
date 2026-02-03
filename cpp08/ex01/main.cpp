#include "Span.hpp"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

int main()
{
	Span sp = Span(5);

	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	try
	{
		std::cout << "sp shortest: " << sp.shortestSpan() << std::endl;
	}
	catch (std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}

	try
	{
		std::cout << "sp longest: " << sp.longestSpan() << std::endl;
	}
	catch (std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}

	{
		Span s(2);
		s.addNumber(42);
		try
		{
			std::cout << "s shortest: " << s.shortestSpan() << std::endl;
		}
		catch (std::exception &e)
		{
			std::cout << "s shortest error: " << e.what() << std::endl;
		}
		try
		{
			std::cout << "s longest: " << s.longestSpan() << std::endl;
		}
		catch (std::exception &e)
		{
			std::cout << "s longest error: " << e.what() << std::endl;
		}
	}

	{
		Span s(3);
		try
		{
			s.addNumber(1);
			s.addNumber(2);
			s.addNumber(3);
			s.addNumber(4);
		}
		catch (std::exception &e)
		{
			std::cout << "overflow add error: " << e.what() << std::endl;
		}
	}

	{
		const int N = 10000;
		Span large(N);
		std::srand(static_cast<unsigned int>(std::time(NULL)));
		for (int i = 0; i < N; ++i)
			large.addNumber(std::rand());
		try
		{
			std::cout << "large shortest: " << large.shortestSpan() << std::endl;
			std::cout << "large longest: " << large.longestSpan() << std::endl;
		}
		catch (std::exception &e)
		{
			std::cout << "large span error: " << e.what() << std::endl;
		}
	}

	{
		std::vector<int> v;
		for (int i = 0; i < 10; ++i)
			v.push_back(i * 7);

		Span s(v.size());
		for (std::vector<int>::iterator it = v.begin(); it != v.end(); ++it)
			s.addNumber(*it);

		try
		{
			std::cout << "v-based shortest: " << s.shortestSpan() << std::endl;
			std::cout << "v-based longest: " << s.longestSpan() << std::endl;
		}
		catch (std::exception &e)
		{
			std::cout << "v-based span error: " << e.what() << std::endl;
		}
	}
	return 0;
}