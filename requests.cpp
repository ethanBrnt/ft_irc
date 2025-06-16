/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   requests.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 14:16:06 by eburnet           #+#    #+#             */
/*   Updated: 2025/06/12 15:34:38 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::welcome(const User &user) const
{
	const std::string	welcome_msg = ":Welcome to the Internet Relay Network " \
				 + user.getNick() + "!" + user.getUsername() \
				 + "@localhost.";

	Server::reply(user.getFd(), "001", user.getNick(), welcome_msg);
}

void Server::cap(const std::string request, User &user)
{
	const std::string	cmd = getNthWord(2, request);
	
	if (cmd == "END")
		return ;
	return (Server::reply(user.getFd(), "CAP", "*", cmd + " :"));
}

void Server::pass(const std::string request, User &user)
{
	const std::string	recv_pass = getNthWord(2, request);

	if (recv_pass != this->passw)
		return ;
	user.setAsLoggedIn();
}

void Server::nick(const std::string request, User &user)
{
	const std::string	nick = getNthWord(2, request);
	
	if (!user.is_logged_in())
		return ;
	if (nick.size() > 9)
		return (Server::reply(user.getFd(), "432", (user.getNick() != "" ? user.getNick() : "*"), nick + " :Erroneus nickname"));
	if (is_nick_in_use(nick))
		return (Server::reply(user.getFd(), "433", (user.getNick() != "" ? user.getNick() : "*"), nick + " :Nickname is already in use"));
	user.setNick(nick);
	if (user.isReady())
		this->welcome(user);
}

void Server::user(const std::string request, User &user)
{
	const std::string	username = getNthWord(2, request);

	if (!user.is_logged_in())
		return (Server::reply(user.getFd(), "464", "*", ":Invalid Password"), this->removeUser(user));
	user.setUsername(username);
	if (user.isReady())
		this->welcome(user);
}

void Server::privmsg(const std::string request, User &user)
{
	const std::string	dest = getNthWord(2, request);
	const std::string	msg = request.substr(0, request.size() - 1);
	const std::string	msg_content = request.substr(request.find_first_of(":") + 1);

	if (!user.isReady())
		return ;
	if (dest[0] == '#' || dest[0] == '&')
	{
		if (!does_chan_exist(dest))
			return (Server::reply(user.getFd(), "403", user.getNick(), ":" + dest));
		this->channels[dest].msgUserToChan(msg, user);
		if (this->automod.is_cmd(msg_content))
			this->automod.processCmd(msg_content, this->channels[dest], user);
		if (!this->channels[dest].is_op(user.getNick()) && this->automod.contains_banned_word(msg_content))
			this->automod.kick(user, this->channels[dest]);
		return ;
	}
	if (!is_nick_in_use(dest))
		return (Server::reply(user.getFd(), "401", user.getNick(), ":" + dest));
	user.msgUserToUser(this->getFdByNick(dest), msg);
}

void Server::join(const std::string request, User &user)
{
	const std::string	chan_name = getNthWord(2, request);

	if (!user.isReady())
		return ;
	if (!does_chan_exist(chan_name))
		this->createChannel(chan_name);
 	this->channels[chan_name].addUser(user, getNthWord(3, request));
}

void Server::kick(const std::string request, User &user)
{
	const std::string	chan_name = getNthWord(2, request);
	const std::string	nick_to_kick = getNthWord(3, request);
	const std::size_t	full_size = 5 + chan_name.size() + 1 + nick_to_kick.size() + 1;
	std::string	msg = request.substr(full_size + 1, request.size() - full_size - 2);

	if (!user.isReady())
		return ;
	std::cout << "kick " << nick_to_kick << " from " << chan_name << " " << msg << std::endl;
	if (this->channels.find(chan_name) == this->channels.end())
		return (Server::reply(user.getFd(), "403", user.getNick(), ":" + chan_name));
	if (!is_nick_in_use(nick_to_kick))
		return (Server::reply(user.getFd(), "401", chan_name, ": " + nick_to_kick));
	if (msg.empty())
		msg = "No given reason.";
	this->channels[chan_name].kick(nick_to_kick, user, msg);
}

void	Server::invite(const std::string request, User &user)
{
	const std::string	nick_to_invite = getNthWord(2, request);
	const std::string	chan_name = getNthWord(3, request);

	if (!user.isReady())
		return ;
	if (!is_nick_in_use(nick_to_invite))
		return (Server::reply(user.getFd(), "401", user.getNick(), ":" + nick_to_invite));
	if (this->channels.find(chan_name) == this->channels.end())
		return (Server::reply(user.getFd(), "403", user.getNick(), ":" + chan_name));
	this->channels[chan_name].invite(nick_to_invite, this->getFdByNick(nick_to_invite), user);
}

void	Server::topic(const std::string request, User &user)
{
	const std::string	chan_name = getNthWord(2, request);
	const std::size_t	cmd_size = 6 + chan_name.size() + 2;
	const std::string	new_topic = request.substr(cmd_size, request.size() - cmd_size - 1);

	if (!user.isReady())
		return ;
	if (this->channels.find(chan_name) == this->channels.end())
		return (Server::reply(user.getFd(), "403", user.getNick(), ":" + chan_name));
	this->channels[chan_name].setTopic(new_topic, user);
}

void Server::mode(const std::string request, User &user)
{
	const std::string	dest = getNthWord(2, request);
	const std::string	mode_list = getNthWord(3, request);
	const std::size_t	cmd_size = 5 + dest.size() + 1 + mode_list.size();

	if (is_nick_in_use(dest))
		return ;
	if (!does_chan_exist(dest))
		return (Server::reply(user.getFd(), "403",  user.getNick(), ":" + dest));
	if (request.size() == cmd_size)
		return ;

	const std::string	arg_list = request.substr(cmd_size + 1);

	if (mode_list[0] != '+' && mode_list[0] != '-')
		return (Server::reply(user.getFd(), "472", dest, mode_list + " :is unknown mode char to me for " + dest));
	this->channels[dest].setMode(mode_list, arg_list, user);
}

void Server::pong(const std::string request, User &user)
{
	const std::string msg = "PONG " + request.substr(5, request.size() - 5) + "\r\n";

	if (!user.isReady())
		return ;
	std::cout << ">" << msg << std::endl;
	send(user.getFd(), msg.c_str(), msg.size(), 0);
}

void Server::quit(const std::string request, User &user)
{
	(void)request;
	this->removeUser(user);
}

