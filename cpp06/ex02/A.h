#if !defined(A_H)
#define A_H

#include "Base.h"

class A : public Base
{

public:
	A();
	A(const A &obj);
	A &operator=(const A &obj);
	~A();
};

#endif // A_H
