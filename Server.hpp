/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 14:52:17 by aevesque          #+#    #+#             */
/*   Updated: 2025/06/11 18:59:11 by eburnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP
#include "irc.hpp"

class Server
{
	public:
		Server(ServerBot &bot);
		~Server();

		int	init(const int port);
		int	setPassword(const char *str);
		void	start(void);

		static void	reply(const int fd, const std::string code, const std::string &nick, const std::string msg);

	private:
		void	processRequest(std::string request, const int &user_fd);

		void	addUser(const int fd);
		void	removeUser(User &user);

		void	createChannel(const std::string &name);

		void	welcome(const User &user) const;
		void	cap(const std::string request, User &user);
		void	pass(const std::string request, User &user);
		void	nick(const std::string request, User &user);
		void	user(const std::string request, User &user);
		void	join(const std::string request, User &user);
		void	privmsg(const std::string request, User &user);
		void	pong(const std::string request, User &user);
		void	mode(const std::string request, User &user);
		void	quit(const std::string request, User &user);
		void	kick(const std::string request, User &user);
		void	invite(const std::string request, User &user);
		void	topic(const std::string request, User &user);

		const int	&getSocket(void) const;
		int		getFdByNick(const std::string &nick) const;
		bool	is_stdin_ready(void) const;
		bool	is_socket_ready(void) const;
		bool	is_passw_valid(const char *passw) const;
		bool	is_passw_needed(void) const;
		bool	is_nick_in_use(const std::string &nick) const;
		bool	does_chan_exist(const std::string &chan_name) const;

		std::string	passw;
		std::vector<pollfd>	fds;
		std::map<int, User>	users;
		std::map<std::string, Channel>	channels;
		std::map<std::string, void (Server::*)(const std::string, User &)> requests;

		ServerBot	&automod;
};
#endif
