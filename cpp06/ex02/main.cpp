
#include "Base.h"
#include "A.h"
#include "B.h"
#include "C.h"

#include <iostream>
#include <cstdlib>
#include <ctime>

Base *generate(void);
void identify(Base *p);
void identify(Base &p);

int main()
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));
	for (int i = 0; i < 10; ++i)
	{
		Base *p = generate();
		std::cout << "identify(Base*): ";
		identify(p);
		std::cout << "identify(Base&): ";
		identify(*p);
		delete p;
	}
	return 0;
}
