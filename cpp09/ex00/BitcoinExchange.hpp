/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 03:16:13 by jcrochet          #+#    #+#             */
/*   Updated: 2026/12/03 03:16:15 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <fstream>
# include <string>
# include <map>
# include <cstdlib>
# include <cctype>

class BitcoinExchange
{
	private:
		std::map<std::string, double>	_db;

		static std::string	trim(const std::string &s);
		static bool			isValidDate(const std::string &date);
		static bool			parseValue(const std::string &str, double &value);
		void				processLine(const std::string &line) const;

	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange();

		bool	loadDatabase(const std::string &filename);
		bool	processInput(const std::string &filename) const;
};

#endif
