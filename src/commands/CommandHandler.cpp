#include "Command.hpp"
#include "Client.hpp"
#include "Server.hpp"

void CommandHandler::dispatch(Server &server, Client &client, const ParsedCommand &parsed) {
    if (parsed.command == "PASS") {
        Commands::pass(server, client, parsed);
    } else if (parsed.command == "NICK") {
        Commands::nick(server, client, parsed);
    } else if (parsed.command == "USER") {
        Commands::user(server, client, parsed);
    } else if (parsed.command == "JOIN") {
        Commands::join(server, client, parsed);
    } else if (parsed.command == "PRIVMSG") {
        Commands::privmsg(server, client, parsed);
    } else {
        server.sendToClient(client.getFd(), ":ft_irc 421 * " + parsed.command + " :Unknown command\r\n");
    }
}
