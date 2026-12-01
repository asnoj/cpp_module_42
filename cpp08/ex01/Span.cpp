#include "Span.hpp"
#include <numeric>
#include <cmath>
#include <limits>

/**
 * @brief Constructor with maximum size limit.
 */
Span::Span(unsigned int n) : _maxSize(n)
{
	_numbers.reserve(n); // Optimization: avoid reallocations
}

/**
 * @brief Copy constructor performing deep copy.
 */
Span::Span(Span const &src) : _maxSize(src._maxSize), _numbers(src._numbers) {}

/**
 * @brief Assignment operator with self-assignment protection.
 */
Span &Span::operator=(Span const &rhs)
{
	if (this != &rhs)
	{
		_maxSize = rhs._maxSize;
		_numbers = rhs._numbers;
	}
	return *this;
}

/**
 * @brief Destructor.
 */
Span::~Span() {}

/**
 * @brief Adds a single integer to the Span.
 *
 * @throw SpanFullException If capacity is reached.
 */
void Span::addNumber(int number)
{
	if (_numbers.size() >= _maxSize)
	{
		throw SpanFullException();
	}
	_numbers.push_back(number);
}

/**
 * @brief Finds the shortest span between any two numbers.
 *
 * @return int Shortest distance.
 * @throw NoSpanException If fewer than 2 elements are stored.
 */
int Span::shortestSpan() const
{
	if (_numbers.size() < 2)
	{
		throw NoSpanException();
	}

	std::vector<int> sorted = _numbers;
	std::sort(sorted.begin(), sorted.end());

	int minSpan = std::numeric_limits<int>::max();
	for (std::size_t i = 0; i < sorted.size() - 1; ++i)
	{
		int diff = sorted[i + 1] - sorted[i];
		if (diff < minSpan)
		{
			minSpan = diff;
		}
	}
	return minSpan;
}

/**
 * @brief Finds the longest span between any two numbers.
 *
 * @return int Longest distance.
 * @throw NoSpanException If fewer than 2 elements are stored.
 */
int Span::longestSpan() const
{
	if (_numbers.size() < 2)
	{
		throw NoSpanException();
	}

	int minVal = *std::min_element(_numbers.begin(), _numbers.end());
	int maxVal = *std::max_element(_numbers.begin(), _numbers.end());

	return maxVal - minVal;
}