/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:01:08 by aevesque          #+#    #+#             */
/*   Updated: 2025/06/12 15:56:43 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Channel.hpp"

Channel::Channel(const std::string &name)
{
	this->name = name;
	this->mode_i = false;
	this->mode_t = false;
	this->mode_k = false;
	this->mode_l = false;
}
Channel::~Channel() {}

void	Channel::addUser(const User &user, const std::string &recv_pass)
{
	if (this->mode_k && recv_pass != this->passw)
		return (Server::reply(user.getFd(), "475", user.getNick(), this->name + " :Cannot join channel, you need the correct key (+k)"));
	if (this->mode_l && this->users.size() >= this->user_limit)
		return (Server::reply(user.getFd(), "471", user.getNick(), this->name + " :Cannot join channel (+l)"));
	if (this->mode_i && !this->is_invited(user))
		return (Server::reply(user.getFd(), "473", user.getNick(), this->name + " :Cannot join channel (+i)"));
	this->users[user.getNick()] = std::make_pair(user, this->users.empty());
	this->msgBroadcast("JOIN " + this->name, user);
	if (this->topic.empty())
		Server::reply(user.getFd(), "331", this->name, ":No topic is set");
	else
		Server::reply(user.getFd(), "332", user.getNick(), this->name + " :" + this->topic);
	Server::reply(user.getFd(), "353", user.getNick(), "= " + this->name + " :" + getUserListAsStr());
	Server::reply(user.getFd(), "366", user.getNick(), this->name + " :End of NICK list");
}

void	Channel::removeUser(const User &user)
{
	if (!is_on_chan(user.getNick()))
		return ;
	this->users.erase(this->users.find(user.getNick()));
}

void	Channel::kick(const std::string &target_nick, const User &origin, const std::string &msg)
{
	const userlist_t::iterator target_user = this->users.find(target_nick);

	if (!is_on_chan(origin.getNick()))
		return (Server::reply(origin.getFd(), "442", this->name, ":You're not on that channel"));
	if (!is_op(origin.getNick()))
		return (Server::reply(origin.getFd(), "482", this->name, ":" + this->name + " You're not channel operator"));
	if (target_user == this->users.end())
		return (Server::reply(origin.getFd(), "441", origin.getNick(), target_nick + " " + this->name + " :They aren't on that channel"));
	this->msgBroadcast("KICK " + this->name + " " + target_nick + " :" + msg, origin);
	this->users.erase(target_user);
}

void	Channel::invite(const std::string &target_nick, const int &target_fd, const User &origin)
{
	if (!is_on_chan(origin.getNick()))
		return (Server::reply(origin.getFd(), "442", this->name, ":You're not on that channel"));
	if (is_on_chan(target_nick))
		return (Server::reply(origin.getFd(), "443", this->name, target_nick + " :is already on channel"));
	if (mode_i == true && !is_op(origin.getNick()))
		return (Server::reply(origin.getFd(), "482", this->name, ":" + this->name +" You're not channel operator"));
	origin.msgUserToUser(target_fd, "INVITE " + target_nick + " :" + this->name);
	this->invite_list.insert(target_nick);
	Server::reply(origin.getFd(), "341", origin.getNick(), target_nick + " :" + this->name);
}

void	Channel::setTopic(const std::string &new_topic, const User &origin)
{
	if (!is_on_chan(origin.getNick()))
			return (Server::reply(origin.getFd(), "442", origin.getNick(), this->name + " :You're not on that channel"));
	if (mode_t == true && !is_op(origin.getNick()))
			return (Server::reply(origin.getFd(), "482", this->name, ":" + this->name + " You're not channel operator"));
	this->topic = new_topic;
	this->msgServerToChan("332", origin.getNick() + " " + this->name, ":" + this->topic);
}

void	Channel::setMode(const std::string &mode_list, const std::string &arg_list, const User &origin)
{
	int	word_index = 1;
	char	current_modifier;
	std::string	target_nick;
	std::string	valid_mode_list;
	std::string	valid_arg_list;

	if (!is_on_chan(origin.getNick()))
		return (Server::reply(origin.getFd(), "442", this->name, ":You're not on that channel"));
	if (!is_op(origin.getNick()))
		return (Server::reply(origin.getFd(), "482", this->name, ":You're not channel operator"));

	this->parseModeInput(mode_list, arg_list, valid_mode_list, valid_arg_list, origin);

	for (std::string::const_iterator it = valid_mode_list.begin(); it != valid_mode_list.end(); it++)
	{
		if (*it == '+' || *it == '-')
			current_modifier = *it;
		else if (*it == 'i')
			this->mode_i = (current_modifier == '+');
		else if (*it == 't')
			this->mode_t = (current_modifier == '+');
		else if (*it == 'k')
		{
			this->mode_k = (current_modifier == '+');
			if (current_modifier == '+')
				this->passw = getNthWord(word_index++, arg_list);
		}
		else if (*it == 'l')
		{
			this->mode_l = (current_modifier == '+');
			if (current_modifier == '+')
				this->user_limit = std::atoi(getNthWord(word_index++, arg_list).c_str());
		}
		else if (*it == 'o')
		{
			target_nick = getNthWord(word_index++, arg_list);
			this->users[target_nick].second = (current_modifier == '+');
		}
	}
	if (valid_mode_list.size())
		this->msgBroadcast("MODE " + this->name + " :" + valid_mode_list + " " + valid_arg_list, origin);
	return ;
}

void	Channel::parseModeInput(const std::string &mode_list, const std::string &arg_list, std::string &mode_list_output, std::string &arg_list_output, const User &origin)
{
	int	word_index = 1;
	char	current_modifier;
	bool	mode_was_set[4] = {false};
	std::string	buffer;

	for (std::string::const_iterator it = mode_list.begin(); it != mode_list.end(); it++)
	{
		if (*it == '+' || *it == '-')
			current_modifier = *it;
		else if (*it == 'i' && !mode_was_set[0])
		{
			if (!mode_list_output.size() || current_modifier != mode_list_output[mode_list_output.find_last_of("+-")])
				mode_list_output += current_modifier;
			mode_list_output += 'i';
			mode_was_set[0] = true;
		}
		else if (*it == 't' && !mode_was_set[1])
		{
			if (!mode_list_output.size() || current_modifier != mode_list_output[mode_list_output.find_last_of("+-")])
				mode_list_output += current_modifier;
			mode_list_output += 't';
			mode_was_set[1] = true;
		}
		else if (*it == 'k' && !mode_was_set[2])
		{
			if (current_modifier == '+')
			{
				buffer = getNthWord(word_index++, arg_list);
				if (!buffer.size())
					continue ;
				arg_list_output += buffer;
			}
			if (!mode_list_output.size() || current_modifier != mode_list_output[mode_list_output.find_last_of("+-")])
				mode_list_output += current_modifier;
			mode_list_output += 'k';
			mode_was_set[2] = true;
		}
		else if (*it == 'l' && !mode_was_set[3])
		{
			if (current_modifier == '+')
			{
				buffer = getNthWord(word_index++, arg_list);
				if (std::atoi(buffer.c_str()) < 0)
					continue ;
				arg_list_output += buffer;
			}
			if (!mode_list_output.size() || current_modifier != mode_list_output[mode_list_output.find_last_of("+-")])
				mode_list_output += current_modifier;
			mode_list_output += 'l';
			mode_was_set[3] = true;
		}
		else if (*it == 'o')
		{
			buffer = getNthWord(word_index++, arg_list);
			if (!is_on_chan(buffer))
			{
				Server::reply(origin.getFd(), "441", origin.getNick(), buffer + " " + this->name + " They aren't on that channel");
				continue ;
			}
			if (!mode_list_output.size() || current_modifier != mode_list_output[mode_list_output.find_last_of("+-")])
				mode_list_output += current_modifier;
			mode_list_output += 'o';
			arg_list_output += buffer;
		}
		else
			return (Server::reply(origin.getFd(), "472", this->name, mode_list + " :is unknown mode char to me for " + this->name));
	}
}

void	Channel::msgBroadcast(const std::string &msg, const User &origin) const
{
	const userlist_t::const_iterator	end = this->users.end();

	for (userlist_t::const_iterator it = this->users.begin(); it != end; it++)
		origin.msgUserToUser((*it).second.first.getFd(), msg);
}

void	Channel::msgUserToChan(const std::string &msg, const User &origin) const
{
	const userlist_t::const_iterator	end = this->users.end();

	for (userlist_t::const_iterator it = this->users.begin(); it != end; it++)
	{
		if ((*it).second.first.getNick() == origin.getNick())
		 	continue ;
		origin.msgUserToUser((*it).second.first.getFd(), msg);
	}
}

void	Channel::msgServerToChan(const std::string &code, const std::string &nick, const std::string &msg) const
{
	const userlist_t::const_iterator	end = this->users.end();

	for (userlist_t::const_iterator it = this->users.begin(); it != end; it++)
		Server::reply((*it).second.first.getFd(), code, nick, msg);
}

const Channel::userlist_t	&Channel::getUserList(void) const
{
	return (this->users);
}

std::string Channel::getUserListAsStr(void) const
{
	const userlist_t::const_iterator end = this->users.end();
	std::string user_list = "@automod";

	for (userlist_t::const_iterator it = this->users.begin(); it != end; it++)
	{
		user_list.append(1, ' ');
		if ((*it).second.second)
			user_list.append(1, '@');
		user_list.append((*it).second.first.getNick());
	}
	return (user_list);
}

const std::string	&Channel::getName(void) const
{
	return (this->name);
}

const std::string	&Channel::getTopic(void) const
{
	return (this->topic);
}

bool	Channel::is_op(const std::string &nick) const
{
	return (this->users.at(nick).second);
}

bool	Channel::is_on_chan(const std::string &nick) const
{
	return (this->users.find(nick) != this->users.end());
}

bool	Channel::is_invited(const User &user)
{
	return (this->invite_list.find(user.getNick()) != this->invite_list.end());
}
