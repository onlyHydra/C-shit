#ifndef B_H
#define B_H

#include "Base.h"

class B : public Base
{
public:
	B();
	B(const B &obj);
	B &operator=(const B &obj);
	~B();
};

#endif // B_H
