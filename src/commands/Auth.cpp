#include "Command.hpp"
#include "Client.hpp"
#include "Server.hpp"

namespace {
bool nickInUse(const Server &server, const std::string &nickname) {
    const std::map<int, Client> &clients = server.getClients();
    std::map<int, Client>::const_iterator it = clients.begin();
    for (; it != clients.end(); ++it) {
        if (it->second.getNickname() == nickname) {
            return true;
        }
    }
    return false;
}
}

void Commands::pass(Server &server, Client &client, const ParsedCommand &parsed) {
    if (parsed.args.empty()) {
        server.sendToClient(client.getFd(), ":ft_irc 461 * PASS :Not enough parameters\r\n");
        return;
    }
    if (parsed.args[0] != server.getPassword()) {
        server.sendToClient(client.getFd(), ":ft_irc 464 * :Password incorrect\r\n");
        return;
    }
    server.markPassAccepted(client.getFd());
    server.sendToClient(client.getFd(), ":ft_irc NOTICE * :Password accepted\r\n");
    server.tryRegister(client);
}

void Commands::nick(Server &server, Client &client, const ParsedCommand &parsed) {
    if (parsed.args.empty()) {
        server.sendToClient(client.getFd(), ":ft_irc 431 * :No nickname given\r\n");
        return;
    }
    const std::string &nickname = parsed.args[0];
    if (nickInUse(server, nickname) && nickname != client.getNickname()) {
        server.sendToClient(client.getFd(), ":ft_irc 433 * " + nickname + " :Nickname is already in use\r\n");
        return;
    }
    client.setNickname(nickname);
    server.tryRegister(client);
}

void Commands::user(Server &server, Client &client, const ParsedCommand &parsed)
{
    
    int fd = client.getFd();

    //Block after registration
    if (client.isRegistered())
    {
        server.sendToClient(fd,
            ":ft_irc 462 * :You may not reregister\r\n");
        return;
    }

    //Check parameters
    if (parsed.args.size() < 1)
    {
        server.sendToClient(fd,
            ":ft_irc 461 * USER :Not enough parameters\r\n");
        return;
    }
    client.setUsername(parsed.args[0]);
    server.tryRegister(client);
}
