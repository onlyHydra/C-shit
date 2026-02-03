/* --- B.cpp --- */

#include "B.h"

B::B() {}

B::B(const B &obj)
{
	static_cast<void>(obj);
}

B &B::operator=(const B &obj)
{
	if (this != &obj)
	{
	}
	return *this;
}

B::~B() {}
