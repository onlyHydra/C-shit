
template <typename T>
typename T::iterator easyfind(T &cont, int val)
{
	typename T::iterator it = std::find(cont.begin(), cont.end(), val);
	if (it == cont.end())
		throw std::runtime_error("easyfind: value not found");
	return it;
}

template <typename T>
typename T::const_iterator easyfind(const T &cont, int val)
{
	typename T::const_iterator it = std::find(cont.begin(), cont.end(), val);
	if (it == cont.end())
		throw std::runtime_error("easyfind: value not found");
	return it;
}


