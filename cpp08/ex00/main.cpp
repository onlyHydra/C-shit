#include "easyfind.hpp"
#include <vector>
#include <deque>
#include <list>
#include <iostream>

int main(void)
{
	std::vector<int> v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);
	v.push_back(4);
	v.push_back(5);

	std::deque<int> d;
	d.push_back(3);
	d.push_back(124);
	d.push_back(5);
	d.push_back(7);
	d.push_back(8);

	std::list<int> l;
	l.push_back(3);
	l.push_back(-2);
	l.push_back(-6);
	l.push_back(9);
	l.push_back(8);

	try
	{
		std::vector<int>::iterator it = easyfind(v, 3);
		std::cout << "Found in vector: " << *it << std::endl;
	}
	catch (std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		std::vector<int>::iterator it2 = easyfind(v, 56);
		std::cout << "Found in vector: " << *it2 << std::endl;
	}
	catch (std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		std::deque<int>::iterator it3 = easyfind(d, 3);
		std::cout << "Found in deque: " << *it3 << std::endl;
	}
	catch (std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		std::deque<int>::iterator it4 = easyfind(d, 56);
		std::cout << "Found in deque: " << *it4 << std::endl;
	}
	catch (std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		std::list<int>::iterator it5 = easyfind(l, 3);
		std::cout << "Found in list: " << *it5 << std::endl;
	}
	catch (std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		std::list<int>::iterator it6 = easyfind(l, 56);
		std::cout << "Found in list: " << *it6 << std::endl;
	}
	catch (std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}
	return 0;
}