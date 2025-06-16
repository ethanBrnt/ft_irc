/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 18:09:30 by aevesque          #+#    #+#             */
/*   Updated: 2025/06/12 15:27:32 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

bool	parsePortNumber(const char *str, int &dest)
{
	if (static_cast<std::string>(str).find_first_not_of("0123456789") != std::string::npos \
			|| static_cast<std::string>(str).size() > 10 )
		return (false);
	dest = std::atoi(str);
	return (dest < 1 ? false : true);
}

std::size_t	getWordSize(const std::string::const_iterator start)
{
	size_t	i = 0;

	while (*(start + i) != ' ' \
		&& *(start + i) != ',' \
		&& *(start + i) != '\0' \
		&& *(start + i) != '\n' \
		&& *(start + i) != '\r')
		i++;
	return (i);
}

std::string	getNthWord(const int n, const std::string src)
{
	std::size_t	count = 0;

	for (int i = 0; i < n - 1; i++)
		count += getWordSize(src.begin() + count) + 1;
	return (src.substr(count, getWordSize(src.begin() + count)));
}

std::size_t	countWords(const std::string &str)
{
	const std::string::const_iterator	end = str.end();
	std::size_t	count = 0;
	bool	last_was_spc = true;

	if (!str.size())
		return (0);
	for (std::string::const_iterator it = str.begin(); it != end; it++)
	{
		count += (last_was_spc && *it != ' ');
		last_was_spc = (*it == ' ');
	}
	return (count);
}
