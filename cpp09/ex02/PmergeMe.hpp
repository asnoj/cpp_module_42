/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 03:15:44 by jcrochet          #+#    #+#             */
/*   Updated: 2026/12/03 03:15:46 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <iostream>
# include <iomanip>
# include <string>
# include <vector>
# include <deque>
# include <utility>
# include <algorithm>
# include <stdexcept>
# include <climits>
# include <cctype>
# include <ctime>

class PmergeMe
{
  private:
	std::vector<unsigned int>	_vector;
	std::deque<unsigned int>	_deque;

	static unsigned int					parseNumber(const std::string &s);
	static std::vector<unsigned int>	sortVector(const std::vector<unsigned int> &input);
	static std::deque<unsigned int>		sortDeque(const std::deque<unsigned int> &input);

  public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();

	void	run(int argc, char **argv);
};

#endif
