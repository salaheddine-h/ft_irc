#ifndef SERVER_HPP
#define SERVER_HPP

#include "Channel.hpp"
#include "Client.hpp"

#include <algorithm>
#include <sys/socket.h>
#include <unistd.h>
#include <map> // name → channel
#include <poll.h>
#include <set> //set → unique tracking 
#include <string>
#include <vector> //vector → poll list
#include <cstdlib>
#include <iostream>
#include <cctype>
#include <fcntl.h>
#include <cstring>
#include <arpa/inet.h>
#include <cerrno>

class Server 
{
    private:
        int _port;
        std::string _password;
        //---------------------//
        int _serverFd;
        bool _running;
        std::vector<pollfd> _pollFds;
        std::map<int, Client> _clients;
        std::map<std::string, Channel> _channels;
        std::set<int> _passAcceptedFds;

    public:
        Server(int port, const std::string &password);
        ~Server();
        bool run();
        bool initSocket();
        void processCommand(Client &client, const std::string &rawMessage);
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
        // void printUsage(const char* programName);
        // std::string resolvePassword(const std::string& input);
        // std::string generateMagicPassword(int length = 12);
};

#endif