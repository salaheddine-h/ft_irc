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

void handlePass(Server &server, Client &client, const ParsedCommand &parsed);
void handleNick(Server &server, Client &client, const ParsedCommand &parsed);
void handleUser(Server &server, Client &client, const ParsedCommand &parsed);
void handleJoin(Server &server, Client &client, const ParsedCommand &parsed);
void handlePrivmsg(Server &server, Client &client, const ParsedCommand &parsed);

#endif