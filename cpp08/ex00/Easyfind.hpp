#ifndef EASYFIND_HPP
#define EASYFIND_HPP

#include <algorithm>
#include <exception>
#include <stdexcept>

/**
 * @brief Custom exception thrown when the searched value is not found.
 */
class NotFoundException : public std::exception
{
public:
	virtual const char *what() const throw()
	{
		return "Element not found in container";
	}
};

/**
 * @brief Finds the first occurrence of an integer value in a container T.
 *
 * @tparam T Sequential container type storing integers.
 * @param container Reference to the container to search within.
 * @param value Integer value to find.
 * @return typename T::iterator Iterator pointing to the first matching element.
 * @throw NotFoundException If value is not present in the container.
 */
template <typename T>
typename T::iterator easyfind(T &container, int value)
{
	typename T::iterator it = std::find(container.begin(), container.end(), value);
	if (it == container.end())
	{
		throw NotFoundException();
	}
	return it;
}

/**
 * @brief Const overload of easyfind for read-only containers.
 */
template <typename T>
typename T::const_iterator easyfind(T const &container, int value)
{
	typename T::const_iterator it = std::find(container.begin(), container.end(), value);
	if (it == container.end())
	{
		throw NotFoundException();
	}
	return it;
}

#endif