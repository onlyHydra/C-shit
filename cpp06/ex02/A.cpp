/* --- A.cpp --- */

#include "A.h"

A::A() {}

A::A(const A& obj)
{
	static_cast<void>(obj);
}

A& A::operator=(const A& obj)
{
	if (this != &obj)
	{
	}
	return *this;
}

A::~A() {}

