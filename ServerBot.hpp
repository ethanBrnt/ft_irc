/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerBot.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 10:12:39 by eburnet           #+#    #+#             */
/*   Updated: 2025/06/12 15:53:26 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVERBOT_HPP
# define SERVERBOT_HPP

#include "irc.hpp"

#define AUTOMOD_PREFIX "@automod"

class ServerBot
{
	public:
		ServerBot();

		bool	is_cmd(const std::string msg) const;
		void	processCmd(const std::string cmd, const Channel &chan, const User &origin);
	
		bool	contains_banned_word(const std::string &msg) const;
		void	kick(const User &user, Channel &chan) const;

	private:
		void	addToBannedWordList(const std::string &words);
		void	rmFromBannedWordList(const std::string &words);

		void	broadcast(const std::string &msg, const Channel &chan) const;

		std::set<std::string>	banned_word_list;
		std::string	prefix;
};
#endif
