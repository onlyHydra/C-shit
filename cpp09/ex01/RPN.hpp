#pragma once

#include <stack>
#include <string>


class RPN{

	private:
		std::stack < double > rpn;
	
		RPN(const RPN& obj);
		RPN&operator=(const RPN& obj);

	public:
		RPN();
		~RPN();
		 bool evaluate(const std::string &expr, double &out) const;
};