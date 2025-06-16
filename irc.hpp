/* ************************************************************************** */
/*                                                                            */
/*                                                       :::     ::::::::   */
/*   irc.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 15:07:34 by aevesque          #+#    #+#             */
/*   Updated: 2025/06/11 20:29:09 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define BUFFER_SIZE 512

#include <sys/types.h>
#include <sys/socket.h>
#include <poll.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <unistd.h>

#include <vector>
#include <map>
#include <utility>
#include <set>
#include <iostream>
#include <cstdlib>
#include <cstring>
class Server;
#include "Server.hpp"
class Channel;
#include "Channel.hpp"
class User;
#include "User.hpp"
class ServerBot;
#include "ServerBot.hpp"

#define	USAGE_ERR "Usage: ./ircserv <port> <password>"
#define INVALID_PORT "Error: invalid port."
#define INVALID_PASSW "Error: invalid password."
#define SOCK_ERR "Error: could not create socket."
#define BIND_ERR "Error: could not bind to socket."
#define LISTEN_ERR "Error: could not listen to socket."
#define CLIENT_FD_ERR "Error: could not accept client."
#define BAD_REQUEST_ERR "Error: bad request: "
#define SERVER_NAME "localhost"

bool	parsePortNumber(const char *str, int &dest);
std::size_t	getWordSize(const std::string::const_iterator start);
std::string	getNthWord(int n, const std::string src);
std::size_t	countWords(const std::string &str);
