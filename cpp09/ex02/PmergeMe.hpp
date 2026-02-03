#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <string>
#include <deque>
#include <vector>
#include <utility>
#include <cstddef>

class PmergeMe
{
public:
	typedef unsigned long long ull;

	PmergeMe(const std::string &str);
	~PmergeMe();

	// parse input and validate
	void parse();
	bool checkDups() const;

	// run Ford-Johnson (merge-insert) algorithm
	void FJMIsort();

	void printDeq(const std::deque<ull> &deq) const;

private:
	PmergeMe();
	PmergeMe(const PmergeMe &);
	PmergeMe &operator=(const PmergeMe &);

	void mergePairs(int left, int right);
	void mergeSortPairs();
	void insertUnsortedIntoSorted();

	std::string _numbers;
	std::vector<std::pair<ull, ull> > _numVec;
	std::deque<ull> _numDeq;
	std::deque<ull> _sortedDeq;
	std::deque<ull> _unsortedDeq;

	double _mergeTime;
	double _insertTime;

	ull _stored;
	bool _hasStored;

	std::size_t _originalSize;
};

#endif // PMERGEME_HPP