#include "MuntantStack.hpp"
#include <iostream>
#include <stack>

int main()
{
	MutantStack<int> mstack;

	mstack.push(5);
	mstack.push(17);
	std::cout << "top: " << mstack.top() << std::endl;

	mstack.pop();
	std::cout << "size after pop: " << mstack.size() << std::endl;

	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);

	std::cout << "\niterating forward:" << std::endl;
	for (MutantStack<int>::iterator it = mstack.begin(); it != mstack.end(); ++it)
		std::cout << *it << std::endl;

	std::cout << "\niterating reverse:" << std::endl;
	for (MutantStack<int>::reverse_iterator rit = mstack.rbegin(); rit != mstack.rend(); ++rit)
		std::cout << *rit << std::endl;

	std::cout << "\ncopy into std::stack and show top:" << std::endl;
	std::stack<int> s(mstack);
	std::cout << "std::stack top: " << s.top() << std::endl;

	const MutantStack<int> cm = mstack;
	std::cout << "\nconst iteration:" << std::endl;
	for (MutantStack<int>::const_iterator cit = cm.begin(); cit != cm.end(); ++cit)
		std::cout << *cit << std::endl;

	return 0;
}