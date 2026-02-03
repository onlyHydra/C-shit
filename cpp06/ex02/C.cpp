/* --- C.cpp --- */

#include "C.h"

C::C() {}

C::C(const C &obj)
{
	static_cast<void>(obj);
}

C &C::operator=(const C &obj)
{
	if (this != &obj)
	{
	}
	return *this;
}

C::~C() {}
