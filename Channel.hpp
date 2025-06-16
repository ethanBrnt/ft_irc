/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 14:15:21 by eburnet           #+#    #+#             */
/*   Updated: 2025/06/12 15:56:21 by aevesque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHANNEL_HPP
# define CHANNEL_HPP

#include "irc.hpp"
#include "User.hpp"

class Channel
{
	public:
		Channel(const std::string &name = "");
		~Channel();

		void	addUser(const User &user, const std::string &recv_pass);

		void	msgUserToChan(const std::string &msg, const User &origin) const;
		void	msgServerToChan(const std::string &code, const std::string &nick, const std::string &msg) const;
		void	msgBroadcast(const std::string &msg, const User &origin) const;

		void	kick(const std::string &target, const User &origin, const std::string &msg);
		void	invite(const std::string &target_nick, const int &target_fd, const User &origin);
		void	setTopic(const std::string &new_topic, const User &origin);

		void	setMode(const std::string &mode_list, const std::string &arg_list, const User &origin);
		void	parseModeInput(const std::string &mode_list, const std::string &arg_list, std::string &mode_list_output, std::string &arg_list_output, const User &user);

		const std::string	&getName(void) const;
		const std::string	&getTopic(void) const;

		void	removeUser(const User &user);

		typedef std::map<std::string, std::pair<User, bool> > userlist_t;
		const userlist_t	&getUserList(void) const;

		bool	is_op(const std::string &nick) const;

	private:
		std::string	getUserListAsStr(void) const;
		bool	is_on_chan(const std::string &nick) const;
		bool	is_invited(const User &user);

		std::string	name;
		std::set<std::string>	invite_list;
		std::string	passw;
		std::string	topic;
		std::size_t	user_limit;
		userlist_t	users;

		bool	mode_i;
		bool	mode_t;
		bool	mode_k;
		bool	mode_l;
};
#endif
