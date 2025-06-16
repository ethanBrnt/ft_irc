# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/26 16:41:29 by eburnet           #+#    #+#              #
#    Updated: 2025/06/10 22:04:02 by aevesque         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = ircserv
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -g3
SRCS = Server.cpp\
       requests.cpp\
       Channel.cpp\
       User.cpp\
       parsing.cpp\
       ServerBot.cpp\
	main.cpp
       
OBJS = $(SRCS:.cpp=.o)
HEADERS = irc.hpp \
	  Server.hpp\
	  ServerBot.hpp\
	  Channel.hpp\
	  User.hpp

all: $(NAME)

$(NAME): $(OBJS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

%.o : %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $(<:.cpp=.o)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
