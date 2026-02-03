
#pragma once

#include <string>

template <typename T, typename F> void iter( T* array, const size_t size, F f)
{
	if (!array)
		return;

	for (size_t i = 0; i < size; i++)
		f(array[i]);
	
}