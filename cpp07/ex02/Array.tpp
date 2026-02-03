#include <stdexcept>

template <typename T>
Array<T>::Array() : _arr(0), _size(0) {}

template <typename T>
Array<T>::Array(unsigned int n) : _arr(0), _size(n)
{
	if (_size > 0)
		_arr = new T[_size]();
}

template <typename T>
Array<T>::Array(const Array &other) : _arr(0), _size(0)
{
	if (other._size > 0)
	{
		_size = other._size;
		_arr = new T[_size];
		for (unsigned int i = 0; i < _size; ++i)
			_arr[i] = other._arr[i];
	}
}

template <typename T>
Array<T> &Array<T>::operator=(const Array &other)
{
	if (this != &other)
	{
		delete[] _arr;
		_arr = 0;
		_size = 0;
		if (other._size > 0)
		{
			_size = other._size;
			_arr = new T[_size];
			for (unsigned int i = 0; i < _size; ++i)
				_arr[i] = other._arr[i];
		}
	}
	return *this;
}

template <typename T>
Array<T>::~Array()
{
	delete[] _arr;
}

template <typename T>
T &Array<T>::operator[](unsigned int index)
{
	if (index >= _size)
		throw std::out_of_range("Array index out of range");
	return _arr[index];
}

template <typename T>
const T &Array<T>::operator[](unsigned int index) const
{
	if (index >= _size)
		throw std::out_of_range("Array index out of range");
	return _arr[index];
}

template <typename T>
unsigned int Array<T>::size() const
{
	return _size;
}
