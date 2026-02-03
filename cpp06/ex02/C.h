#ifndef C_H
#define C_H

#include "Base.h"

class C : public Base
{
public:
	C();
	C(const C &obj);
	C &operator=(const C &obj);
	~C();
};

#endif // C_H
