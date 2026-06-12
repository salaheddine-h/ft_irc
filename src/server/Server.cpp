#include "Server.hpp"
#include "Command.hpp"

// std::cout<<"Last ini function call 9baal mn run method"<<std::endl;

Server::Server(int port, const std::string &password)
    : _port(port), _password(password), _serverFd(-1), _running(false) {}

Server::~Server()
{
    if (_serverFd >= 0)
        close(_serverFd);

    std::map<int, Client>::iterator it = _clients.begin();
    for (; it != _clients.end(); ++it)
        close(it->first);
}

////////////////////////////////////////////////////////////
// COMMAND PROCESSING
////////////////////////////////////////////////////////////

void Server::processCommand(Client &client, const std::string &rawMessage)
{
    std::cout << "[CMD] fd=" << client.getFd()
              << " raw=" << rawMessage << std::endl;

        ParsedCommand parsed = Parser::parse(rawMessage);
    if (parsed.command.empty())
        return;

    CommandHandler::dispatch(*this, client, parsed);
}

////////////////////////////////////////////////////////////
// SEND
////////////////////////////////////////////////////////////

void Server::sendToClient(int clientFd, const std::string &message) const
{
    if (clientFd < 0)
        return;

    ssize_t ret = send(clientFd, message.c_str(), message.size(), 0);
    if (ret < 0)
        std::cerr << "send() failed for fd " << clientFd << std::endl;
}

////////////////////////////////////////////////////////////
// REGISTRATION LOGIC
////////////////////////////////////////////////////////////

void Server::tryRegister(Client &client)
{
    std::cout << "PASS="
          << isPassAccepted(client.getFd())
          << std::endl;

    std::cout << "NICK="
            << client.getNickname()
            << std::endl;

    std::cout << "USER="
            << client.getUsername()
            << std::endl;
    if (client.isRegistered())
        return;

    // PASS must be validated first
    if (!isPassAccepted(client.getFd()))
        return;

    // Need both NICK and USER
    if (client.getNickname().empty() || client.getUsername().empty())
        return;

    client.setRegistered(true);

    sendToClient(client.getFd(),
        ":ft_irc 001 " + client.getNickname() +
        " :Welcome to ft_irc\r\n");
}

////////////////////////////////////////////////////////////
// CHANNEL MANAGEMENT
////////////////////////////////////////////////////////////

Channel &Server::getOrCreateChannel(const std::string &channelName)
{
    std::map<std::string, Channel>::iterator it = _channels.find(channelName);

    if (it == _channels.end())
    {
        _channels.insert(std::make_pair(channelName, Channel(channelName)));
        it = _channels.find(channelName);
    }

    return it->second;
}

Channel *Server::findChannel(const std::string &channelName)
{
    std::map<std::string, Channel>::iterator it = _channels.find(channelName);

    if (it == _channels.end())
        return 0;

    return &it->second;
}

////////////////////////////////////////////////////////////
// AUTH (PASS)
////////////////////////////////////////////////////////////

bool Server::isPassAccepted(int clientFd) const
{
    return _passAcceptedFds.find(clientFd) != _passAcceptedFds.end();
}

void Server::markPassAccepted(int clientFd)
{
    _passAcceptedFds.insert(clientFd);
}

////////////////////////////////////////////////////////////
// GETTERS
////////////////////////////////////////////////////////////

const std::string &Server::getPassword() const
{
    return _password;
}

const std::map<int, Client> &Server::getClients() const
{
    return _clients;
}

////////////////////////////////////////////////////////////
// CLIENT REMOVAL (VERY IMPORTANT)
////////////////////////////////////////////////////////////

void Server::removeClient(int clientFd)
{
    std::cout << "[DISCONNECT] fd=" << clientFd << std::endl;

    // Remove from all channels
    std::map<std::string, Channel>::iterator channelIt = _channels.begin();
    for (; channelIt != _channels.end(); ++channelIt)
        channelIt->second.removeUser(clientFd);

    // Remove from auth tracking
    _passAcceptedFds.erase(clientFd);

    // Remove from clients map safely
    std::map<int, Client>::iterator itClient = _clients.find(clientFd);
    if (itClient != _clients.end())
        _clients.erase(itClient);

    // Remove from poll list
    std::vector<pollfd>::iterator it = _pollFds.begin();
    for (; it != _pollFds.end(); ++it)
    {
        if (it->fd == clientFd)
        {
            _pollFds.erase(it);
            break;
        }
    }

    // Close socket
    close(clientFd);
}
