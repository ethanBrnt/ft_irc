/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 14:15:18 by eburnet           #+#    #+#             */
/*   Updated: 2025/06/12 15:24:31 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

int main(int argc, char **argv)
{
	ServerBot	automod;
	Server	server(automod);
	int port;
	
	if (argc != 3)
		return (std::cout << USAGE_ERR << std::endl, 1);
	if (!parsePortNumber(argv[1], port))
		return (std::cout << INVALID_PORT << std::endl, 1);
	if (server.setPassword(argv[2]))
		return (std::cout << INVALID_PASSW << std::endl, 1);
	if (server.init(port))
		return (1);
	server.start();
	return (0);
}
