NAME = ircserv

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -Iinclude

SRCS = \
	src/main.cpp \
	src/server/Server.cpp \
	src/server/Network.cpp \
	src/server/PollManager.cpp \
	src/client/Client.cpp \
	src/channel/Channel.cpp \
	src/parser/Parser.cpp \
	src/commands/CommandHandler.cpp \
	src/commands/Auth.cpp \
	src/commands/Join.cpp \
	src/commands/Privmsg.cpp \
	src/utils/Utils.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
