#include "Server.hpp"
#include "Command.hpp"

#include <algorithm>
#include <sys/socket.h>
#include <unistd.h>

Server::Server(int port, const std::string &password)
    : _port(port), _password(password), _serverFd(-1), _running(false) {}

Server::~Server() {
    if (_serverFd >= 0) {
        close(_serverFd);
    }
    std::map<int, Client>::iterator it = _clients.begin();
    for (; it != _clients.end(); ++it) {
        close(it->first);
    }
}

void Server::processCommand(Client &client, const std::string &rawMessage) {
    ParsedCommand parsed = Parser::parse(rawMessage);
    if (parsed.command.empty()) {
        return;
    }
    CommandHandler::dispatch(*this, client, parsed);
}

void Server::sendToClient(int clientFd, const std::string &message) const {
    if (clientFd < 0) {
        return;
    }
    send(clientFd, message.c_str(), message.size(), 0);
}

void Server::tryRegister(Client &client) {
    if (client.isRegistered()) {
        return;
    }
    if (!isPassAccepted(client.getFd())) {
        return;
    }
    if (client.getNickname().empty() || client.getUsername().empty()) {
        return;
    }
    client.setRegistered(true);
    sendToClient(client.getFd(), ":ft_irc 001 " + client.getNickname() + " :Welcome to ft_irc\r\n");
}

Channel &Server::getOrCreateChannel(const std::string &channelName) {
    std::map<std::string, Channel>::iterator it = _channels.find(channelName);
    if (it == _channels.end()) {
        _channels.insert(std::make_pair(channelName, Channel(channelName)));
        it = _channels.find(channelName);
    }
    return it->second;
}

Channel *Server::findChannel(const std::string &channelName) {
    std::map<std::string, Channel>::iterator it = _channels.find(channelName);
    if (it == _channels.end()) {
        return 0;
    }
    return &it->second;
}

bool Server::isPassAccepted(int clientFd) const {
    return _passAcceptedFds.find(clientFd) != _passAcceptedFds.end();
}

void Server::markPassAccepted(int clientFd) {
    _passAcceptedFds.insert(clientFd);
}

const std::string &Server::getPassword() const {
    return _password;
}

const std::map<int, Client> &Server::getClients() const {
    return _clients;
}

void Server::removeClient(int clientFd) {
    std::map<std::string, Channel>::iterator channelIt = _channels.begin();
    for (; channelIt != _channels.end(); ++channelIt) {
        channelIt->second.removeUser(clientFd);
    }

    _passAcceptedFds.erase(clientFd);
    _clients.erase(clientFd);

    std::vector<pollfd>::iterator it = _pollFds.begin();
    for (; it != _pollFds.end(); ++it) {
        if (it->fd == clientFd) {
            _pollFds.erase(it);
            break;
        }
    }
    close(clientFd);
}
