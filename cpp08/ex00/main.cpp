#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include "Easyfind.hpp"

int main(void)
{
	std::cout << "--- Test 1: std::vector<int> ---" << std::endl;
	std::vector<int> vec;
	vec.push_back(10);
	vec.push_back(20);
	vec.push_back(30);
	vec.push_back(40);

	try
	{
		std::vector<int>::iterator it = ::easyfind(vec, 30);
		std::cout << "Found element: " << *it << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	try
	{
		std::cout << "Searching for missing element 99..." << std::endl;
		::easyfind(vec, 99);
	}
	catch (const std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	std::cout << "\n--- Test 2: std::list<int> ---" << std::endl;
	std::list<int> lst;
	lst.push_back(100);
	lst.push_back(200);
	lst.push_back(300);

	try
	{
		std::list<int>::iterator it = ::easyfind(lst, 200);
		std::cout << "Found element: " << *it << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	std::cout << "\n--- Test 3: std::deque<int> ---" << std::endl;
	std::deque<int> deq;
	deq.push_back(1);
	deq.push_back(2);
	deq.push_back(3);

	try
	{
		std::deque<int>::iterator it = ::easyfind(deq, 1);
		std::cout << "Found element: " << *it << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	return 0;
}
