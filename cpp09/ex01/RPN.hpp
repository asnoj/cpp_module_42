/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 03:15:53 by jcrochet          #+#    #+#             */
/*   Updated: 2026/12/03 03:15:55 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

# include <iostream>
# include <sstream>
# include <stack>
# include <list>
# include <string>
# include <stdexcept>
# include <climits>

class RPN
{
  private:
	// std::stack utilise std::deque par defaut : on lui donne une std::list
	// pour garder std::deque libre pour l'ex02.
	std::stack<int, std::list<int> >	_stack;

	static bool	isOperator(const std::string &token);
	static bool	isNumber(const std::string &token);
	void		applyOperator(char op);

  public:
	RPN();
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	~RPN();

	int	evaluate(const std::string &expression);
};

#endif
