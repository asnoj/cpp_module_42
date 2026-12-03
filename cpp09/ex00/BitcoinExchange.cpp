/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 02:56:50 by jcrochet          #+#    #+#             */
/*   Updated: 2026/12/03 02:56:53 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

/* ---------------------------- Forme canonique ----------------------------- */

BitcoinExchange::BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _db(other._db)
{
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_db = other._db;
	return (*this);
}

BitcoinExchange::~BitcoinExchange()
{
}

/* -------------------------------- Outils ---------------------------------- */

// Enleve les espaces / tabulations / \r au debut et a la fin
std::string BitcoinExchange::trim(const std::string &s)
{
	std::string::size_type	start = s.find_first_not_of(" \t\r\n");
	std::string::size_type	end;

	if (start == std::string::npos)
		return ("");
	end = s.find_last_not_of(" \t\r\n");
	return (s.substr(start, end - start + 1));
}

// Verifie le format YYYY-MM-DD et que la date existe vraiment
// (mois 1-12, nombre de jours du mois, annees bissextiles)
bool BitcoinExchange::isValidDate(const std::string &date)
{
	int	daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	int	year;
	int	month;
	int	day;
	bool	leap;

	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return (false);
	for (size_t i = 0; i < date.size(); i++)
		if (i != 4 && i != 7 && !std::isdigit(static_cast<unsigned char>(date[i])))
			return (false);
	year = std::atoi(date.substr(0, 4).c_str());
	month = std::atoi(date.substr(5, 2).c_str());
	day = std::atoi(date.substr(8, 2).c_str());
	if (month < 1 || month > 12 || day < 1)
		return (false);
	leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
	if (month == 2 && leap)
		return (day <= 29);
	return (day <= daysInMonth[month - 1]);
}

// Accepte un entier ou un float : [+-]chiffres[.chiffres]
// Le signe est accepte ici pour pouvoir afficher "not a positive number"
bool BitcoinExchange::parseValue(const std::string &str, double &value)
{
	size_t	i = 0;
	bool	hasDigit = false;
	bool	hasDot = false;

	if (str.empty())
		return (false);
	if (str[i] == '-' || str[i] == '+')
		i++;
	for (; i < str.size(); i++)
	{
		if (std::isdigit(static_cast<unsigned char>(str[i])))
			hasDigit = true;
		else if (str[i] == '.' && !hasDot)
			hasDot = true;
		else
			return (false);
	}
	if (!hasDigit)
		return (false);
	value = std::strtod(str.c_str(), NULL);
	return (true);
}

/* ------------------------------ Base (data.csv) --------------------------- */

bool BitcoinExchange::loadDatabase(const std::string &filename)
{
	std::ifstream			file(filename.c_str());
	std::string				line;
	std::string::size_type	sep;
	double					rate;

	if (!file.is_open())
	{
		std::cerr << "Error: could not open database." << std::endl;
		return (false);
	}
	std::getline(file, line); // en-tete "date,exchange_rate"
	while (std::getline(file, line))
	{
		line = trim(line);
		if (line.empty())
			continue ;
		sep = line.find(',');
		if (sep == std::string::npos
			|| !isValidDate(line.substr(0, sep))
			|| !parseValue(line.substr(sep + 1), rate) || rate < 0)
		{
			std::cerr << "Error: corrupted database => " << line << std::endl;
			return (false);
		}
		_db[line.substr(0, sep)] = rate;
	}
	if (_db.empty())
	{
		std::cerr << "Error: empty database." << std::endl;
		return (false);
	}
	return (true);
}

/* ------------------------------ Fichier input ----------------------------- */

void BitcoinExchange::processLine(const std::string &line) const
{
	std::string::size_type							sep = line.find('|');
	std::string										date;
	double											value;
	std::map<std::string, double>::const_iterator	it;

	if (sep == std::string::npos)
	{
		std::cerr << "Error: bad input => " << trim(line) << std::endl;
		return ;
	}
	date = trim(line.substr(0, sep));
	if (!isValidDate(date) || !parseValue(trim(line.substr(sep + 1)), value))
	{
		std::cerr << "Error: bad input => " << trim(line) << std::endl;
		return ;
	}
	if (value < 0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return ;
	}
	if (value > 1000)
	{
		std::cerr << "Error: too large a number." << std::endl;
		return ;
	}
	// upper_bound = 1er element STRICTEMENT superieur a date.
	// L'element juste avant est donc : la date exacte si elle existe,
	// sinon la date inferieure la plus proche (ce que demande le sujet).
	it = _db.upper_bound(date);
	if (it == _db.begin())
	{
		std::cerr << "Error: no data before => " << date << std::endl;
		return ;
	}
	--it;
	std::cout << date << " => " << value << " = " << value * it->second << std::endl;
}

bool BitcoinExchange::processInput(const std::string &filename) const
{
	std::ifstream	file(filename.c_str());
	std::string		line;
	bool			firstLine = true;

	if (!file.is_open())
	{
		std::cerr << "Error: could not open file." << std::endl;
		return (false);
	}
	while (std::getline(file, line))
	{
		if (firstLine)
		{
			firstLine = false;
			if (trim(line) == "date | value")
				continue ;
		}
		if (trim(line).empty())
			continue ;
		processLine(line);
	}
	return (true);
}
