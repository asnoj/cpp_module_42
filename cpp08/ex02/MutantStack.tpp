#ifndef MUTANTSTACK_TPP
#define MUTANTSTACK_TPP

/**
 * @brief Default Constructor.
 */
template <typename T, typename Container>
MutantStack<T, Container>::MutantStack() : std::stack<T, Container>() {}

/**
 * @brief Copy Constructor.
 */
template <typename T, typename Container>
MutantStack<T, Container>::MutantStack(MutantStack const &src) : std::stack<T, Container>(src) {}

/**
 * @brief Assignment Operator.
 */
template <typename T, typename Container>
MutantStack<T, Container> &MutantStack<T, Container>::operator=(MutantStack const &rhs)
{
	if (this != &rhs)
	{
		std::stack<T, Container>::operator=(rhs);
	}
	return *this;
}

/**
 * @brief Destructor.
 */
template <typename T, typename Container>
MutantStack<T, Container>::~MutantStack() {}

/**
 * @brief Returns an iterator pointing to the first element of the underlying container.
 */
template <typename T, typename Container>
typename MutantStack<T, Container>::iterator MutantStack<T, Container>::begin()
{
	return this->c.begin();
}

/**
 * @brief Returns an iterator pointing to the past-the-end element of the underlying container.
 */
template <typename T, typename Container>
typename MutantStack<T, Container>::iterator MutantStack<T, Container>::end()
{
	return this->c.end();
}

/**
 * @brief Returns a const_iterator pointing to the first element of the underlying container.
 */
template <typename T, typename Container>
typename MutantStack<T, Container>::const_iterator MutantStack<T, Container>::begin() const
{
	return this->c.begin();
}

/**
 * @brief Returns a const_iterator pointing to the past-the-end element of the underlying container.
 */
template <typename T, typename Container>
typename MutantStack<T, Container>::const_iterator MutantStack<T, Container>::end() const
{
	return this->c.end();
}

/**
 * @brief Returns a reverse_iterator pointing to the last element of the underlying container.
 */
template <typename T, typename Container>
typename MutantStack<T, Container>::reverse_iterator MutantStack<T, Container>::rbegin()
{
	return this->c.rbegin();
}

/**
 * @brief Returns a reverse_iterator pointing to the element preceding the first element.
 */
template <typename T, typename Container>
typename MutantStack<T, Container>::reverse_iterator MutantStack<T, Container>::rend()
{
	return this->c.rend();
}

/**
 * @brief Returns a const_reverse_iterator pointing to the last element.
 */
template <typename T, typename Container>
typename MutantStack<T, Container>::const_reverse_iterator MutantStack<T, Container>::rbegin() const
{
	return this->c.rbegin();
}

/**
 * @brief Returns a const_reverse_iterator pointing to the element preceding the first element.
 */
template <typename T, typename Container>
typename MutantStack<T, Container>::const_reverse_iterator MutantStack<T, Container>::rend() const
{
	return this->c.rend();
}

#endif