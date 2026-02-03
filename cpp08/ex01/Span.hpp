#pragma once

#include <vector>

class Span{


	private:
		unsigned int N;	
		std::vector <int> cont;

	public:
		Span();
		Span(unsigned int N);
		Span(const Span& obj);
		Span& operator=(const Span& obj);
		~Span();

		void addNumber(int n);
		int shortestSpan();
		int longestSpan();
};