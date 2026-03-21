#include "Command.hpp"
#include "Channel.hpp"
#include "Client.hpp"
#include "Server.hpp"

void Commands::privmsg(Server &server, Client &client, const ParsedCommand &parsed) {
    if (!client.isRegistered()) {
        server.sendToClient(client.getFd(), ":ft_irc 451 * :You have not registered\r\n");
        return;
    }
    if (parsed.args.size() < 2) {
        server.sendToClient(client.getFd(), ":ft_irc 461 * PRIVMSG :Not enough parameters\r\n");
        return;
    }

    const std::string &target = parsed.args[0];
    const std::string &message = parsed.args[1];

    if (!target.empty() && target[0] == '#') {
        Channel *channel = server.findChannel(target);
        if (!channel) {
            server.sendToClient(client.getFd(), ":ft_irc 403 " + target + " :No such channel\r\n");
            return;
        }
        if (!channel->hasUser(client.getFd())) {
            server.sendToClient(client.getFd(), ":ft_irc 442 " + target + " :You're not on that channel\r\n");
            return;
        }

        channel->broadcast(server, ":" + client.getNickname() + " PRIVMSG " + target + " :" + message + "\r\n", client.getFd());
    }
}
