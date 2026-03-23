#ifndef COMMAND_HPP
#define COMMAND_HPP

#include "Parser.hpp"

class Server;
class Client;

class CommandHandler 
{
    public:
        static void dispatch(Server &server, Client &client, const ParsedCommand &parsed);
};

namespace Commands {
    void pass(Server &server, Client &client, const ParsedCommand &parsed);
    void nick(Server &server, Client &client, const ParsedCommand &parsed);
    void user(Server &server, Client &client, const ParsedCommand &parsed);
    void join(Server &server, Client &client, const ParsedCommand &parsed);
    void privmsg(Server &server, Client &client, const ParsedCommand &parsed);
}

#endif