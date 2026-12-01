#ifndef MUTANTSTACK_HPP
#define MUTANTSTACK_HPP

#include <stack>
#include <deque>

/**
 * @brief MutantStack: An iterable wrapper over std::stack.
 *
 * Class declaration header file.
 *
 * @tparam T Type of elements stored in the stack.
 * @tparam Container Underlying container type (defaults to std::deque<T>).
 */
template <typename T, typename Container = std::deque<T> >
class MutantStack : public std::stack<T, Container>
{
public:
	// Orthodox Canonical Form
	MutantStack();
	MutantStack(MutantStack const &src);
	MutantStack &operator=(MutantStack const &rhs);
	virtual ~MutantStack();

	// Iterator Type Definitions
	typedef typename Container::iterator iterator;
	typedef typename Container::const_iterator const_iterator;
	typedef typename Container::reverse_iterator reverse_iterator;
	typedef typename Container::const_reverse_iterator const_reverse_iterator;

	// Iterator Member Functions
	iterator begin();
	iterator end();

	const_iterator begin() const;
	const_iterator end() const;

	reverse_iterator rbegin();
	reverse_iterator rend();

	const_reverse_iterator rbegin() const;
	const_reverse_iterator rend() const;
};

// Include the template implementation file at the end of the header
# include "MutantStack.tpp"

#endif