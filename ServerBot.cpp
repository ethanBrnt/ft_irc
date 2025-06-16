/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerBot.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aevesque <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 15:42:44 by aevesque          #+#    #+#             */
/*   Updated: 2025/06/12 15:42:47 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ServerBot.hpp"

ServerBot::ServerBot() : prefix(AUTOMOD_PREFIX) {}

bool	ServerBot::is_cmd(const std::string msg) const
{
	return (msg.substr(0, this->prefix.size()) == this->prefix);
}

void	ServerBot::processCmd(const std::string cmd, const Channel &chan, const User &origin)
{
	const std::string	first_word = getNthWord(2, cmd);
	const std::size_t	cmd_size = this->prefix.size() + 1 + first_word.size() + 1;

	if (first_word == "hello" || first_word == "hi" || cmd_size - 1 == cmd.size())
		return (this->broadcast("PRIVMSG " + chan.getName() + " hi", chan));
	if (!chan.is_op(origin.getNick()))
		return (this->broadcast("PRIVMSG " + chan.getName() + " you're not operator in this channel", chan));

	const std::string	args = cmd.substr(cmd_size);

	if (first_word == "add")
		this->addToBannedWordList(args);
	else if (first_word == "rm")
		this->rmFromBannedWordList(args);
	else
		this->broadcast("PRIVMSG " + chan.getName() + " idk that", chan);
}

bool	ServerBot::contains_banned_word(const std::string &msg) const
{
	const size_t	word_count = countWords(msg) + 1;

	for (size_t i = 1; i < word_count; i++)
		if (this->banned_word_list.find(getNthWord(i, msg)) != this->banned_word_list.end())
			return (true);
	return (false);
}

void	ServerBot::addToBannedWordList(const std::string &words)
{
	const size_t	word_count = countWords(words) + 1;

	for (size_t i = 1; i < word_count; i++)
		this->banned_word_list.insert(getNthWord(i, words));
}

void	ServerBot::rmFromBannedWordList(const std::string &words)
{
	const size_t	word_count = countWords(words) + 1;
	std::set<std::string>::iterator	elem;

	for (size_t i = 1; i < word_count; i++)
	{
		elem = this->banned_word_list.find(getNthWord(i, words));
		if (elem != this->banned_word_list.end())
			this->banned_word_list.erase(elem);
	}
}

void	ServerBot::kick(const User &user, Channel &chan) const
{
	this->broadcast("KICK " + chan.getName() + " " + user.getNick() + " AutoMod banned word", chan);
	chan.removeUser(user);
}

void	ServerBot::broadcast(const std::string &msg, const Channel &chan) const
{
	const std::string	full_msg = ":automod!bot@localhost " + msg + "\r\n";
	const Channel::userlist_t	user_list = chan.getUserList();
	const Channel::userlist_t::const_iterator	end = user_list.end();

	std::cout << ">" << full_msg << std::endl;
	for (Channel::userlist_t::const_iterator it = user_list.begin(); it != end; it++)
		send((*it).second.first.getFd(), full_msg.c_str(), full_msg.size(), 0);
}
