#include "Command.hpp"
#include "Channel.hpp"
#include "Client.hpp"
#include "Server.hpp"

void Commands::join(Server &server, Client &client, const ParsedCommand &parsed) {
    if (!client.isRegistered()) {
        server.sendToClient(client.getFd(), ":ft_irc 451 * :You have not registered\r\n");
        return;
    }
    if (parsed.args.empty()) {
        server.sendToClient(client.getFd(), ":ft_irc 461 * JOIN :Not enough parameters\r\n");
        return;
    }

    const std::string &channelName = parsed.args[0];
    Channel &channel = server.getOrCreateChannel(channelName);
    if (!channel.hasUser(client.getFd())) {
        channel.addUser(client.getFd());
        channel.broadcast(server, ":" + client.getNickname() + " JOIN " + channelName + "\r\n", -1);
    }
}
