#if !defined(HEADER_HPP)
#define HEADER_HPP

template <typename T>
void swap(T &x, T &y)
{
	x += y;
	y = x - y;
	x = x - y;
}
template <typename T>
T min(T x, T y)
{
	return x > y ? y : x;
}
template <typename T>
T max(T x, T y)
{
	return x > y ? x : y;
}

#endif // HEADER_HPP
