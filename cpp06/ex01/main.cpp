/* --- main.cpp for ex01: test Serializer --- */

#include "Serializer.h"
#include <iostream>

int main()
{
	Data d(1, 3.14, 'A', true, "stack-data");
	Data *pd = &d;

	uintptr_t raw = Serializer::serialize(pd);
	Data *pd2 = Serializer::deserialize(raw);

	std::cout << "Original pointer: " << pd << std::endl;
	std::cout << "Serialized value: " << raw << std::endl;
	std::cout << "Deserialized pointer: " << pd2 << std::endl;
	std::cout << "Round-trip equality: " << (pd == pd2 ? "true" : "false") << std::endl;
	std::cout << "Original values: i=" << pd->i << ", d=" << pd->d << ", c=" << pd->c << ", b=" << pd->b << ", s=" << pd->s << std::endl;
	std::cout << "Deserialized values: i=" << pd2->i << ", d=" << pd2->d << ", c=" << pd2->c << ", b=" << pd2->b << ", s=" << pd2->s << std::endl;

	// Also test heap allocation
	Data *h = new Data(99, 2.718, 'H', false, "heap-data");
	uintptr_t rawh = Serializer::serialize(h);
	Data *h2 = Serializer::deserialize(rawh);
	std::cout << "Heap pointer: " << h << ", deserialized: " << h2 << ", equal: " << (h == h2 ? "true" : "false") << std::endl;
	std::cout << "Heap values: i=" << h->i << ", d=" << h->d << ", c=" << h->c << ", b=" << h->b << ", s=" << h->s << std::endl;
	std::cout << "Deserialized heap values: i=" << h2->i << ", d=" << h2->d << ", c=" << h2->c << ", b=" << h2->b << ", s=" << h2->s << std::endl;
	delete h;

	return 0;
}
