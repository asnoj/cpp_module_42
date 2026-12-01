#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Span.hpp"

int main(void)
{
	std::cout << "--- Test 1: Subject example ---" << std::endl;
	Span sp = Span(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);

	std::cout << "Shortest span: " << sp.shortestSpan() << " (Expected: 2)" << std::endl;
	std::cout << "Longest span:  " << sp.longestSpan() << " (Expected: 14)" << std::endl;

	std::cout << "\n--- Test 2: Range insertion with 10,000 numbers ---" << std::endl;
	Span bigSpan(10000);
	std::vector<int> v;
	std::srand(std::time(NULL));

	for (int i = 0; i < 10000; ++i)
	{
		v.push_back(std::rand());
	}

	try
	{
		bigSpan.addNumber(v.begin(), v.end());
		std::cout << "Successfully added 10,000 numbers!" << std::endl;
		std::cout << "Shortest span: " << bigSpan.shortestSpan() << std::endl;
		std::cout << "Longest span:  " << bigSpan.longestSpan() << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	std::cout << "\n--- Test 3: Exceptions tests ---" << std::endl;
	try
	{
		Span emptySpan(5);
		emptySpan.shortestSpan();
	}
	catch (const std::exception &e)
	{
		std::cout << "Empty span test: " << e.what() << std::endl;
	}

	try
	{
		Span fullSpan(2);
		fullSpan.addNumber(1);
		fullSpan.addNumber(2);
		fullSpan.addNumber(3); // Should throw full exception
	}
	catch (const std::exception &e)
	{
		std::cout << "Full span test: " << e.what() << std::endl;
	}

	return 0;
}