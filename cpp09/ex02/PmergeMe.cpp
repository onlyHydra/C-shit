#include "PmergeMe.hpp"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <climits>
#include <iomanip>
#include <cstdlib>
#include <cerrno>
#include <sys/time.h>
#include <vector>

PmergeMe::PmergeMe(const std::string &str)
	: _numbers(str), _mergeTime(0.0), _insertTime(0.0), _stored(0), _hasStored(false), _originalSize(0)
{
	try
	{
		this->parse();
	}
	catch (std::runtime_error &e)
	{
		if (e.what() && e.what()[0] != '\0')
			std::cerr << e.what() << std::endl;
		return;
	}
	this->FJMIsort();
}

PmergeMe::~PmergeMe()
{
}

static double now_us()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return tv.tv_sec * 1e6 + tv.tv_usec;
}

void PmergeMe::parse()
{
	if (_numbers.find_first_not_of("0123456789 ") != std::string::npos)
		throw std::runtime_error("Error");

	std::istringstream iss(_numbers);
	std::string token;
	while (iss >> token)
	{
		errno = 0;
		unsigned long long val = strtoull(token.c_str(), NULL, 10);
		if ((val == ULLONG_MAX && errno == ERANGE) || (token.size() > 0 && token[0] == '-'))
			throw std::runtime_error("Error");
		_numDeq.push_back(val);
	}

	if (_numDeq.empty())
		throw std::runtime_error("Error");

	if (std::count(_numDeq.begin(), _numDeq.end(), 0) > 0)
		throw std::runtime_error("Error");

	{
		std::vector<ull> tmp(_numDeq.begin(), _numDeq.end());
		std::sort(tmp.begin(), tmp.end());
		for (size_t i = 1; i < tmp.size(); ++i)
		{
			if (tmp[i] == tmp[i - 1])
				throw std::runtime_error("Error");
		}
	}

	_originalSize = _numDeq.size();

	std::cout << "Before: ";
	this->printDeq(_numDeq);

	if (_numDeq.size() == 1)
	{
		std::cout << "After: ";
		this->printDeq(_numDeq);
		std::cout << "Time to process a range of 1 elements with std::vector : 0.000000 us" << std::endl;
		std::cout << "Time to process a range of 1 elements with std::deque  : 0.000000 us" << std::endl;
		throw std::runtime_error("");
	}
}

void PmergeMe::printDeq(const std::deque<PmergeMe::ull> &deq) const
{
	for (std::deque<PmergeMe::ull>::const_iterator it = deq.begin(); it != deq.end(); ++it)
	{
		std::cout << *it;
		if (it + 1 != deq.end())
			std::cout << " ";
	}
	std::cout << std::endl;
}

bool PmergeMe::checkDups() const
{
	std::vector<ull> tmp(_numDeq.begin(), _numDeq.end());
	std::sort(tmp.begin(), tmp.end());
	for (size_t i = 1; i < tmp.size(); ++i)
	{
		if (tmp[i] == tmp[i - 1])
			return true;
	}
	return false;
}

void PmergeMe::mergePairs(int left, int right)
{
	if (left >= right)
		return;
	int mid = left + (right - left) / 2;
	mergePairs(left, mid);
	mergePairs(mid + 1, right);

	int n1 = mid - left + 1;
	int n2 = right - mid;
	std::vector<std::pair<ull, ull> > L(n1), R(n2);
	for (int i = 0; i < n1; ++i)
		L[i] = _numVec[left + i];
	for (int j = 0; j < n2; ++j)
		R[j] = _numVec[mid + 1 + j];

	int i = 0, j = 0, k = left;
	while (i < n1 && j < n2)
	{
		if (L[i].second <= R[j].second)
			_numVec[k++] = L[i++];
		else
			_numVec[k++] = R[j++];
	}
	while (i < n1)
		_numVec[k++] = L[i++];
	while (j < n2)
		_numVec[k++] = R[j++];
}

void PmergeMe::mergeSortPairs()
{
	for (std::vector<std::pair<ull, ull> >::iterator it = _numVec.begin(); it != _numVec.end(); ++it)
	{
		if (it->second < it->first)
			std::swap(it->first, it->second);
	}
	if (!_numVec.empty())
		mergePairs(0, static_cast<int>(_numVec.size()) - 1);
}

void PmergeMe::insertUnsortedIntoSorted()
{
	std::vector<ull> sorted;
	sorted.reserve(_originalSize);

	if (!_numVec.empty())
	{
		sorted.push_back(_numVec[0].first);
		sorted.push_back(_numVec[0].second);
		for (std::vector<std::pair<ull, ull> >::iterator pit = _numVec.begin() + 1; pit != _numVec.end(); ++pit)
		{
			sorted.push_back(pit->second);
			_unsortedDeq.push_back(pit->first);
		}
	}

	if (_hasStored)
		_unsortedDeq.push_back(_stored);

	size_t m = _unsortedDeq.size();
	std::vector<size_t> jac;
	if (m > 0)
	{
		// J0 = 0, J1 = 1
		jac.push_back(0);
		jac.push_back(1);
		while (jac.back() < m)
		{
			size_t sz = jac.size();
			size_t next = jac[sz - 1] + 2 * jac[sz - 2];
			if (next <= jac.back())
				break;
			jac.push_back(next);
		}
	}

	std::vector<int> order;
	order.reserve(m);
	if (m > 0)
	{
		for (int k = static_cast<int>(jac.size()) - 1; k >= 1; --k)
		{
			size_t start = jac[k - 1];
			size_t end = jac[k];
			if (start >= m)
				continue;
			if (end > m)
				end = m;
			for (int idx = static_cast<int>(end) - 1; idx >= static_cast<int>(start); --idx)
			{
				order.push_back(idx);
				if ((size_t)order.size() == m)
					break;
			}
			if ((size_t)order.size() == m)
				break;
		}
		for (int i = 0; (size_t)i < m && (size_t)order.size() < m; ++i)
		{
			bool found = false;
			for (size_t j = 0; j < order.size(); ++j)
				if (order[j] == i)
				{
					found = true;
					break;
				}
			if (!found)
				order.push_back(i);
		}
	}

	for (size_t oi = 0; oi < order.size(); ++oi)
	{
		int idx = order[oi];
		ull val = _unsortedDeq[idx];
		std::vector<ull>::iterator pos = std::lower_bound(sorted.begin(), sorted.end(), val);
		sorted.insert(pos, val);
	}

	_sortedDeq.clear();
	for (size_t i = 0; i < sorted.size(); ++i)
		_sortedDeq.push_back(sorted[i]);
}

void PmergeMe::FJMIsort()
{
	double tstart = now_us();

	_hasStored = false;
	_numVec.clear();
	for (std::deque<ull>::iterator it = _numDeq.begin(); it != _numDeq.end();)
	{
		ull a = *it;
		++it;
		if (it == _numDeq.end())
		{
			_hasStored = true;
			_stored = a;
			break;
		}
		ull b = *it;
		++it;
		_numVec.push_back(std::make_pair(a, b));
	}

	mergeSortPairs();

	double tpairend = now_us();
	_mergeTime = tpairend - tstart; 

	_unsortedDeq.clear();

	double tinsertstart = now_us();
	insertUnsortedIntoSorted();
	double tinsertend = now_us();
	_insertTime = tinsertend - tinsertstart;

	std::cout << "After: ";
	this->printDeq(_sortedDeq);

	std::cout.setf(std::ios::fixed);
	std::cout << std::setprecision(6);
	std::cout << "Time to process a range of " << _originalSize << " elements with std::vector : " << _mergeTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _originalSize << " elements with std::deque  : " << _insertTime << " us" << std::endl;
}