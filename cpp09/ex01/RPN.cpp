/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 03:15:57 by jcrochet          #+#    #+#             */
/*   Updated: 2026/12/03 03:15:59 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN()
{
}

RPN::RPN(const RPN &other) : _stack(other._stack)
{
}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		_stack = other._stack;
	return (*this);
}

RPN::~RPN()
{
}

bool RPN::isOperator(const std::string &token)
{
	return (token.size() == 1 && (token[0] == '+' || token[0] == '-'
			|| token[0] == '*' || token[0] == '/'));
}

bool RPN::isNumber(const std::string &token)
{
	return (token.size() == 1 && token[0] >= '0' && token[0] <= '9');
}

void RPN::applyOperator(char op)
{
	long long	a;
	long long	b;
	long long	result = 0;

	if (_stack.size() < 2)
		throw std::runtime_error("Error: not enough operands");
	b = _stack.top();
	_stack.pop();
	a = _stack.top();
	_stack.pop();
	if (op == '+')
		result = a + b;
	else if (op == '-')
		result = a - b;
	else if (op == '*')
		result = a * b;
	else if (op == '/')
	{
		if (b == 0)
			throw std::runtime_error("Error: division by zero");
		result = a / b;
	}
	if (result > INT_MAX || result < INT_MIN)
		throw std::runtime_error("Error: overflow");
	_stack.push(static_cast<int>(result));
}

int RPN::evaluate(const std::string &expression)
{
	std::istringstream	iss(expression);
	std::string			token;

	while (!_stack.empty())
		_stack.pop();
	while (iss >> token)
	{
		if (isNumber(token))
			_stack.push(token[0] - '0');
		else if (isOperator(token))
			applyOperator(token[0]);
		else
			throw std::runtime_error("Error: invalid token '" + token + "'");
	}
	if (_stack.size() != 1)
		throw std::runtime_error("Error: invalid expression");
	return (_stack.top());
}
