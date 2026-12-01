#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <exception>
#include <stdexcept>
#include <algorithm>
#include <iterator>

class Span
{
private:
	unsigned int _maxSize;
	std::vector<int> _numbers;

	Span(); // Prevent default instantiation without size

public:
	// Orthodox Canonical Form
	Span(unsigned int n);
	Span(Span const &src);
	Span &operator=(Span const &rhs);
	~Span();

	// Member functions
	void addNumber(int number);

	/**
	 * @brief Adds a sequence of elements using a range of iterators.
	 *
	 * @tparam InputIterator Iterator type supporting input operations.
	 * @param first Iterator to the beginning of the range.
	 * @param last Iterator to the end of the range.
	 */
	template <typename InputIterator>
	void addNumber(InputIterator first, InputIterator last)
	{
		std::size_t count = std::distance(first, last);
		if (_numbers.size() + count > _maxSize)
		{
			throw SpanFullException();
		}
		_numbers.insert(_numbers.end(), first, last);
	}

	int shortestSpan() const;
	int longestSpan() const;

	// Custom exceptions
	class SpanFullException : public std::exception
	{
	public:
		virtual const char *what() const throw()
		{
			return "Span is full: Cannot add more numbers";
		}
	};

	class NoSpanException : public std::exception
	{
	public:
		virtual const char *what() const throw()
		{
			return "Not enough elements to calculate span (minimum 2 required)";
		}
	};
};

#endif