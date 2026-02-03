/* --- Serializer.h --- */

/* ------------------------------------------
Author: undefined
Date: 10/22/2025
------------------------------------------ */

#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <stdint.h>
#include <string>

struct Data
{
	int i;
	double d;
	char c;
	bool b;
	std::string s;

	Data() : i(0), d(0.0), c('\0'), b(false), s("") {}

	Data(int ii, double dd, char cc, bool bb, const std::string &ss)
		: i(ii), d(dd), c(cc), b(bb), s(ss) {}
};

class Serializer
{
public:
	static uintptr_t serialize(Data *ptr);
	static Data *deserialize(uintptr_t raw);

private:
	Serializer();
	Serializer(const Serializer &obj);
	Serializer &operator=(const Serializer &obj);
	~Serializer(){};
};

#endif // SERIALIZER_H
