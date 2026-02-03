#pragma once

#include <algorithm>
#include <stdexcept>

template <typename T>
typename T::iterator easyfind(T &cont, int val);

template <typename T>
typename T::const_iterator easyfind(const T &cont, int val);

#include "easyfind.tpp"