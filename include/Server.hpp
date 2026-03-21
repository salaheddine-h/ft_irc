#ifndef SERVER_HPP
#define SERVER_HPP

#include "Channel.hpp"
#include "Client.hpp"

#include <map>
#include <poll.h>
#include <set>
#include <string>
#include <vector>

class Server {
public:
    Server(int port, const std::string &password);
    ~Server();

    void run();
    void processCommand(Client &client, const std::string &rawMessage);

    bool initSocket();
    void acceptNewClients();
    bool handleClientData(int clientFd);
    void removeClient(int clientFd);

    void sendToClient(int clientFd, const std::string &message) const;
    void tryRegister(Client &client);

    Channel &getOrCreateChannel(const std::string &channelName);
    Channel *findChannel(const std::string &channelName);

    bool isPassAccepted(int clientFd) const;
    void markPassAccepted(int clientFd);
    const std::string &getPassword() const;
    const std::map<int, Client> &getClients() const;

private:
    int _port;
    std::string _password;
    int _serverFd;
    bool _running;
    std::vector<pollfd> _pollFds;
    std::map<int, Client> _clients;
    std::map<std::string, Channel> _channels;
    std::set<int> _passAcceptedFds;
};

#endif