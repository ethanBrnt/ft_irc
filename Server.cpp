/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:01:37 by aevesque          #+#    #+#             */
/*   Updated: 2025/06/12 15:49:33 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

Server::Server(ServerBot &bot) : automod(bot)
{
	this->requests["PASS"] = &Server::pass;
	this->requests["CAP"] = &Server::cap;
	this->requests["NICK"] = &Server::nick;
	this->requests["USER"] = &Server::user;
	this->requests["PRIVMSG"] = &Server::privmsg;
	this->requests["JOIN"] = &Server::join;
	this->requests["TOPIC"] = &Server::topic;
	this->requests["MODE"] = &Server::mode;
	this->requests["KICK"] = &Server::kick;
	this->requests["INVITE"] = &Server::invite;
	this->requests["PING"] = &Server::pong;
	this->requests["QUIT"] = &Server::quit;
}

Server::~Server()
{
	if (this->fds.empty())
		return ;
	for (std::vector<pollfd>::iterator it = this->fds.begin() + 1; it != this->fds.end(); it++)
		close((*it).fd);
}

int	Server::init(const int port)
{
	const int	socket_fd = socket(AF_INET, SOCK_STREAM, 0);
	const struct sockaddr_in	sock_addr = {AF_INET, htons(port), {htonl(INADDR_LOOPBACK)}, {0}};
	const bool	op_value = true;
	
	if (socket_fd == -1)
		return (std::cout << SOCK_ERR << std::endl, 1);
	setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &op_value, sizeof(int));
	this->fds.push_back((pollfd){0, POLLIN, 0});
	this->fds.push_back((pollfd){socket_fd, POLLIN, 0});
	if (bind(socket_fd, (struct sockaddr *)&sock_addr, sizeof(sockaddr_in)))
		return (std::cout << BIND_ERR << std::endl, 1);
	if (listen(socket_fd, 20))
		return (std::cout << LISTEN_ERR	<< std::endl, 1);
	return (0);
}

void	Server::start(void)
{
	int	poll_count;
	char	received[BUFFER_SIZE + 1] = {0};
	int	received_size;

	for (std::string stdin_input = ""; stdin_input != "quit" && stdin_input != "exit";)
	{
		poll_count = poll(&this->fds[0], this->fds.size(), -1);
		if (is_stdin_ready())
			std::cin >> stdin_input, poll_count--;
		if (is_socket_ready())
			addUser(accept(this->getSocket(), NULL, NULL)), poll_count--;
		for (std::vector<pollfd>::iterator it = this->fds.begin() + 2; it != this->fds.end() && poll_count; it++)
		{
			if ((*it).revents & POLLIN)
			{
				poll_count--;
				received_size = recv((*it).fd, received, BUFFER_SIZE, 0);
				if (received_size <= 0)
				{
				 	this->removeUser(this->users[(*it).fd]);
					continue ;
				}
				received[received_size] = 0;
				processRequest(received, (*it).fd);
				std::memset(&received, 0, received_size);
			}
		}
	}
}

void	Server::processRequest(std::string request, const int &user_fd)
{
	std::size_t	eol_index;
	std::string	line;
	std::string	first_word;
	User	&current_user = this->users[user_fd];

	std::cout << "<" << request << std::endl;
	request = current_user.getStoredRequest() + request;
	if (request.find("\r\n") == std::string::npos)
		return (this->users[user_fd].storePartialRequest(request));
	current_user.clearStoredRequest();
	for (std::size_t start = 0; start < request.size(); start = eol_index + 1)
	{
		eol_index = request.find_first_of("\n", start);
		if (eol_index == std::string::npos)
			eol_index = request.size();
		line = request.substr(start, eol_index - start);
		first_word = getNthWord(1, line);
		if (this->requests.find(first_word) != this->requests.end())
			(this->*requests[first_word]) (line, this->users[user_fd]);
		else
			std::cout << BAD_REQUEST_ERR << "|" << first_word << "|" << std::endl;
	}
}

void   Server::reply(const int fd, const std::string code, const std::string &nick, const std::string msg)
{
       const std::string	full_msg = ":localhost " + code + " " + nick + " " + msg + "\r\n";

	std::cout << ">" << full_msg << std::endl;
	send(fd, full_msg.c_str(), full_msg.size(), 0);
}

void	Server::addUser(const int fd)
{
	if (fd < 0)
		return (std::cout << CLIENT_FD_ERR << std::endl, (void)0);
	this->fds.push_back((pollfd){fd, POLLIN, 0});
	this->users[fd] = User(fd);
}

void	Server::removeUser(User &user)
{
	std::vector<pollfd>::iterator	it = this->fds.begin();

	for (std::map<std::string, Channel>::iterator it = this->channels.begin(); it != this->channels.end(); it++)
		(*it).second.removeUser(user); //remove from all channels
	while ((*it).fd != user.getFd())
		it++;
	this->users.erase(this->users.find((*it).fd));//erase from Server::users
	close((*it).fd);//close fd
	this->fds.erase(it);//erase from pollfd_vec
}

void	Server::createChannel(const std::string &name)
{
	std::cout << "created channel " << name << std::endl;
	this->channels[name] = Channel(name);
}

int	Server::getFdByNick(const std::string &nick) const
{
	const std::map<int, User>::const_iterator	end = this->users.end();

	for (std::map<int, User>::const_iterator it = this->users.begin(); it != end; it++)
		if ((*it).second.getNick() == nick)
			return ((*it).second.getFd());
	return (-1);
}

int	Server::setPassword(const char *passw)
{
	if (!is_passw_valid(passw))
		return (1);
	this->passw = passw;
	return (0);
}

const int	&Server::getSocket(void) const
{
	return (this->fds[1].fd);
}

bool	Server::is_stdin_ready(void) const
{
	return (this->fds[0].revents & POLLIN);
}

bool	Server::is_socket_ready(void) const
{
	return (this->fds[1].revents & POLLIN);
}

bool	Server::is_passw_valid(const char *passw) const
{
	const std::string	passw_as_str = static_cast<std::string>(passw);

	if (!passw_as_str.size())
		return (false);
	if (passw_as_str.find_first_of(' ') != std::string::npos)
		return (false);
	return (true);
}

bool	Server::is_nick_in_use(const std::string &nick) const
{
	if (nick == "automod")
		return (true);
	for (std::map<int, User>::const_iterator it = this->users.begin(); it != this->users.end(); it++)
		if ((*it).second.getNick() == nick)
			return (true);
	return (false);
}

bool	Server::does_chan_exist(const std::string &chan_name) const
{
	return (this->channels.find(chan_name) != this->channels.end());
}
