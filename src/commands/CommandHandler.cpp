#include "Command.hpp"
#include "Client.hpp"
#include "Server.hpp"

void CommandHandler::dispatch(Server &server, Client &client, const ParsedCommand &parsed) {
    if (parsed.command == "PASS") {
        handlePass(server, client, parsed);
    } else if (parsed.command == "NICK") {
        handleNick(server, client, parsed);
    } else if (parsed.command == "USER") {
        handleUser(server, client, parsed);
    } else if (parsed.command == "JOIN") {
        handleJoin(server, client, parsed);
    } else if (parsed.command == "PRIVMSG") {
        handlePrivmsg(server, client, parsed);
    } else {
        server.sendToClient(client.getFd(), ":ft_irc 421 * " + parsed.command + " :Unknown command\r\n");
    }
}
