/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 03:15:14 by jcrochet          #+#    #+#             */
/*   Updated: 2026/12/03 03:15:15 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

/* ---------------------------- Forme canonique ----------------------------- */

PmergeMe::PmergeMe()
{
}

PmergeMe::PmergeMe(const PmergeMe &other)
	: _vector(other._vector), _deque(other._deque)
{
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_vector = other._vector;
		_deque = other._deque;
	}
	return (*this);
}

PmergeMe::~PmergeMe()
{
}

/* -------------------------------- Parsing --------------------------------- */

// Uniquement des chiffres (donc pas de '-', pas de '+'), et <= INT_MAX
unsigned int PmergeMe::parseNumber(const std::string &s)
{
	unsigned long	value = 0;

	if (s.empty())
		throw std::runtime_error("Error");
	for (size_t i = 0; i < s.size(); i++)
	{
		if (!std::isdigit(static_cast<unsigned char>(s[i])))
			throw std::runtime_error("Error");
		value = value * 10 + (s[i] - '0');
		if (value > INT_MAX)
			throw std::runtime_error("Error");
	}
	return (static_cast<unsigned int>(value));
}

/* ------------------------ Ford-Johnson : std::vector ---------------------- */

std::vector<unsigned int> PmergeMe::sortVector(const std::vector<unsigned int> &input)
{
	if (input.size() <= 1)
		return (input);

	// 1. On forme des paires (grand, petit). Un element impair reste seul.
	std::vector<std::pair<unsigned int, unsigned int> >	pairs;
	for (size_t i = 0; i + 1 < input.size(); i += 2)
	{
		if (input[i] > input[i + 1])
			pairs.push_back(std::make_pair(input[i], input[i + 1]));
		else
			pairs.push_back(std::make_pair(input[i + 1], input[i]));
	}
	bool			hasStraggler = (input.size() % 2 != 0);
	unsigned int	straggler = hasStraggler ? input[input.size() - 1] : 0;

	// 2. On trie recursivement les "grands" avec le meme algorithme.
	std::vector<unsigned int>	bigs;
	for (size_t i = 0; i < pairs.size(); i++)
		bigs.push_back(pairs[i].first);
	bigs = sortVector(bigs);

	// 3. On retrouve le "petit" associe a chaque grand, dans l'ordre trie.
	//    Le tableau "used" evite de prendre 2 fois la meme paire (doublons).
	std::vector<unsigned int>	pend;
	std::vector<bool>			used(pairs.size(), false);
	for (size_t i = 0; i < bigs.size(); i++)
	{
		for (size_t j = 0; j < pairs.size(); j++)
		{
			if (!used[j] && pairs[j].first == bigs[i])
			{
				used[j] = true;
				pend.push_back(pairs[j].second);
				break ;
			}
		}
	}

	// 4. Chaine principale : pend[0] (forcement <= bigs[0]) puis tous les grands.
	//    bigPos[k] = position actuelle de bigs[k] dans la chaine.
	std::vector<unsigned int>	chain;
	chain.push_back(pend[0]);
	chain.insert(chain.end(), bigs.begin(), bigs.end());
	std::vector<size_t>	bigPos(bigs.size());
	for (size_t i = 0; i < bigs.size(); i++)
		bigPos[i] = i + 1;

	// 5. Insertion des petits dans l'ordre de Jacobsthal (3,2, 5,4, 11..6, 21..12...)
	//    Chaque pend[k] est cherche par dichotomie seulement AVANT son grand bigs[k].
	size_t	n = pend.size();
	size_t	prevJ = 1;
	size_t	currJ = 3;
	while (prevJ < n)
	{
		for (size_t k = std::min(currJ, n); k > prevJ; k--)
		{
			size_t	idx = k - 1;
			std::vector<unsigned int>::iterator	pos = std::lower_bound(
				chain.begin(), chain.begin() + bigPos[idx], pend[idx]);
			size_t	insertAt = pos - chain.begin();
			chain.insert(pos, pend[idx]);
			for (size_t m = 0; m < bigPos.size(); m++)
				if (bigPos[m] >= insertAt)
					bigPos[m]++;
		}
		size_t	next = currJ + 2 * prevJ;
		prevJ = currJ;
		currJ = next;
	}

	// 6. L'element impair est insere en dernier, dans toute la chaine.
	if (hasStraggler)
		chain.insert(std::lower_bound(chain.begin(), chain.end(), straggler), straggler);
	return (chain);
}

/* ------------------------ Ford-Johnson : std::deque ----------------------- */

std::deque<unsigned int> PmergeMe::sortDeque(const std::deque<unsigned int> &input)
{
	if (input.size() <= 1)
		return (input);

	std::deque<std::pair<unsigned int, unsigned int> >	pairs;
	for (size_t i = 0; i + 1 < input.size(); i += 2)
	{
		if (input[i] > input[i + 1])
			pairs.push_back(std::make_pair(input[i], input[i + 1]));
		else
			pairs.push_back(std::make_pair(input[i + 1], input[i]));
	}
	bool			hasStraggler = (input.size() % 2 != 0);
	unsigned int	straggler = hasStraggler ? input[input.size() - 1] : 0;

	std::deque<unsigned int>	bigs;
	for (size_t i = 0; i < pairs.size(); i++)
		bigs.push_back(pairs[i].first);
	bigs = sortDeque(bigs);

	std::deque<unsigned int>	pend;
	std::deque<bool>			used(pairs.size(), false);
	for (size_t i = 0; i < bigs.size(); i++)
	{
		for (size_t j = 0; j < pairs.size(); j++)
		{
			if (!used[j] && pairs[j].first == bigs[i])
			{
				used[j] = true;
				pend.push_back(pairs[j].second);
				break ;
			}
		}
	}

	std::deque<unsigned int>	chain;
	chain.push_back(pend[0]);
	chain.insert(chain.end(), bigs.begin(), bigs.end());
	std::deque<size_t>	bigPos(bigs.size());
	for (size_t i = 0; i < bigs.size(); i++)
		bigPos[i] = i + 1;

	size_t	n = pend.size();
	size_t	prevJ = 1;
	size_t	currJ = 3;
	while (prevJ < n)
	{
		for (size_t k = std::min(currJ, n); k > prevJ; k--)
		{
			size_t	idx = k - 1;
			std::deque<unsigned int>::iterator	pos = std::lower_bound(
				chain.begin(), chain.begin() + bigPos[idx], pend[idx]);
			size_t	insertAt = pos - chain.begin();
			chain.insert(pos, pend[idx]);
			for (size_t m = 0; m < bigPos.size(); m++)
				if (bigPos[m] >= insertAt)
					bigPos[m]++;
		}
		size_t	next = currJ + 2 * prevJ;
		prevJ = currJ;
		currJ = next;
	}

	if (hasStraggler)
		chain.insert(std::lower_bound(chain.begin(), chain.end(), straggler), straggler);
	return (chain);
}

/* --------------------------------- Run ------------------------------------ */

void PmergeMe::run(int argc, char **argv)
{
	clock_t	start;
	double	vectorTime;
	double	dequeTime;

	if (argc < 2)
		throw std::runtime_error("Error");
	for (int i = 1; i < argc; i++)
		parseNumber(argv[i]); // validation avant tout affichage

	std::cout << "Before:";
	for (int i = 1; i < argc; i++)
		std::cout << " " << parseNumber(argv[i]);
	std::cout << std::endl;

	// Le chrono inclut la gestion des donnees (remplissage) + le tri
	start = std::clock();
	_vector.clear();
	for (int i = 1; i < argc; i++)
		_vector.push_back(parseNumber(argv[i]));
	_vector = sortVector(_vector);
	vectorTime = static_cast<double>(std::clock() - start) / CLOCKS_PER_SEC * 1000.0;

	start = std::clock();
	_deque.clear();
	for (int i = 1; i < argc; i++)
		_deque.push_back(parseNumber(argv[i]));
	_deque = sortDeque(_deque);
	dequeTime = static_cast<double>(std::clock() - start) / CLOCKS_PER_SEC * 1000.0;

	std::cout << "After:";
	for (size_t i = 0; i < _vector.size(); i++)
		std::cout << " " << _vector[i];
	std::cout << std::endl;

	std::cout << std::fixed << std::setprecision(3);
	std::cout << "Time to process a range of " << _vector.size()
		<< " elements with std::vector : " << vectorTime << " ms" << std::endl;
	std::cout << "Time to process a range of " << _deque.size()
		<< " elements with std::deque  : " << dequeTime << " ms" << std::endl;
}
