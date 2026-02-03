#include "RPN.hpp"

#include <sstream>
#include <iostream>
#include <cctype>
#include <cstdlib>

RPN::RPN()
{
}

RPN::~RPN()
{
}

bool RPN::evaluate(const std::string &expr, double &out) const
{
	std::istringstream iss(expr);
	std::string token;
	std::stack<double> st;

	bool anyToken = false;
	while (iss >> token)
	{
		anyToken = true;
		if (token.size() == 1 && std::isdigit(static_cast<unsigned char>(token[0])))
		{
			st.push(static_cast<double>(token[0] - '0'));
			continue;
		}

		// operator: + - * /
		if (token.size() == 1)
		{
			char op = token[0];
			if (op == '+' || op == '-' || op == '*' || op == '/')
			{
				if (st.size() < 2)
					return false;
				double b = st.top();
				st.pop();
				double a = st.top();
				st.pop();
				double r = 0.0;
				if (op == '+')
					r = a + b;
				else if (op == '-')
					r = a - b;
				else if (op == '*')
					r = a * b;
				else // '/'
				{
					if (b == 0.0)
						return false;
					r = a / b;
				}
				st.push(r);
				continue;
			}
		}

		return false;
	}

	if (!anyToken)
		return false;

	if (st.size() != 1)
		return false;

	out = st.top();
	return true;
}