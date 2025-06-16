/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   User.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:01:42 by aevesque          #+#    #+#             */
/*   Updated: 2025/06/12 15:57:27 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "User.hpp"

User::User(int fd)
{
	this->fd = fd;
	this->welcomed = false;
	this->logged_in = false;
	this->stored_request = "";
}

User::~User() {};

const std::string &User::getNick(void) const
{
	return (this->nick);
}

void User::setNick(const std::string &nick)
{
	this->nick = nick;
}

const std::string &User::getUsername(void) const
{
	return(this->username);
}

void User::setUsername(const std::string &username)
{
	this->username = username;
}

const int &User::getFd(void) const
{
	return (this->fd);
}

const std::string	&User::getStoredRequest() const
{
	return (this->stored_request);
}

void	User::storePartialRequest(const std::string &request)
{
	this->stored_request = request;
}

void	User::clearStoredRequest(void)
{
	this->stored_request = "";
}

void	User::msgUserToUser(const int fd, std::string msg) const
{
	const std::string	full_msg = ":" + this->nick + "!" + this->username + "@" + SERVER_NAME \
				      + " " + msg + "\r\n";

	std::cout << ">" << full_msg << std::endl;
	send(fd, full_msg.c_str(), full_msg.size(), 0);
}

bool	User::is_logged_in(void) const
{
	return (this->logged_in);
}

void	User::setAsLoggedIn(void)
{
	this->logged_in = true;
}

bool	User::isReady(void)
{
	if (this->welcomed)
		return (true);
	if (this->username.empty() || this->nick.empty())
		return (false);
	return (this->welcomed = true, true);
}
