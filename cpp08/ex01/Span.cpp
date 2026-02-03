#include "Span.hpp"
#include <stdexcept>
#include <iostream>
#include <algorithm>

Span::Span() : N(0), cont(0)
{
}

Span::Span(unsigned int N) : N(N), cont(0) {}

Span::~Span() {}

Span::Span(const Span &src) : N(src.N), cont(src.cont) {}

Span &Span::operator=(const Span &src)
{
	if (this != &src)
	{
		this->N = src.N;
		cont = src.cont;
	}
	return *this;
}

void Span::addNumber(int n)
{
	if (cont.size() >= N)
		throw std::runtime_error("Maximum number of elements reached");
	cont.push_back(n);
}

int Span::shortestSpan()
{
	if (cont.size() < 2)
		throw std::runtime_error("No shortest span possible");

	sort(cont.begin(), cont.end());
	int shortest_span = cont[1] - cont[0];
	for (std::vector<int>::iterator it = this->cont.begin() + 1; it < this->cont.end(); it++)
	{
		int diff = *it - *(it - 1);
		if (diff < shortest_span)
			shortest_span = diff;
	}
	return shortest_span;
}

int Span::longestSpan()
{
	if (cont.size() < 2)
		throw std::runtime_error("Cannot find longest span with less than 2 elements!");
	sort(cont.begin(), cont.end());
	return (*(cont.end() - 1) - *(cont.begin()));
}