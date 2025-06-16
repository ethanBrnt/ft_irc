/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   User.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 14:58:59 by aevesque          #+#    #+#             */
/*   Updated: 2025/06/12 15:55:59 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef USER_HPP
# define USER_HPP

#include "irc.hpp"

class User
{
	public:
		User(const int fd = 0);
		~User();
		
		void	setNick(const std::string &nick);
		const std::string	&getNick(void) const;
		void	setUsername(const std::string &username);
		const std::string	&getUsername(void) const;
		const int	&getFd(void) const;

		bool	isReady(void);
		void	msgUserToUser(const int fd, std::string msg) const;

		const	std::string	&getStoredRequest() const;
		void	storePartialRequest(const std::string &request);
		void	clearStoredRequest(void);

		bool	is_logged_in(void) const;
		void	setAsLoggedIn(void);
	private:
		std::string	username;
		std::string	nick;
		int		fd;
		bool		logged_in;
		bool		welcomed;

		std::string	stored_request;
};
#endif
