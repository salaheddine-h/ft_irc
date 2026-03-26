#include "Server.hpp"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <sys/socket.h>
#include <unistd.h>

bool Server::initSocket() 
{
    _serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (_serverFd < 0) 
    {
        std::cerr << "socket() failed" << std::endl;
        return false;
    }

    int opt = 1;
    if (setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "setsockopt() failed" << std::endl;
        return false;
    }

    if (fcntl(_serverFd, F_SETFL, O_NONBLOCK) < 0) {
        std::cerr << "fcntl() failed" << std::endl;
        return false;
    }

    sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(_port);

    if (bind(_serverFd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cerr << "bind() failed" << std::endl;
        return false;
    }
    if (listen(_serverFd, SOMAXCONN) < 0) {
        std::cerr << "listen() failed" << std::endl;
        return false;
    }
    return true;
}

void Server::acceptNewClients() {
    while (true) {
        sockaddr_in clientAddr;
        socklen_t len = sizeof(clientAddr);
        int clientFd = accept(_serverFd, reinterpret_cast<sockaddr *>(&clientAddr), &len);
        if (clientFd < 0) {
            if (errno == EWOULDBLOCK || errno == EAGAIN) {
                break;
            }
            break;
        }

        if (fcntl(clientFd, F_SETFL, O_NONBLOCK) < 0) {
            close(clientFd);
            continue;
        }

        _clients.insert(std::make_pair(clientFd, Client(clientFd)));
        pollfd pfd;
        pfd.fd = clientFd;
        pfd.events = POLLIN;
        pfd.revents = 0;
        _pollFds.push_back(pfd);
        sendToClient(clientFd, ":ft_irc NOTICE * :Connected to ft_irc\r\n");
    }
}

bool Server::handleClientData(int clientFd) {
    char buffer[513];
    const ssize_t bytesRead = recv(clientFd, buffer, 512, 0);
    if (bytesRead <= 0) {
        return false;
    }
    buffer[bytesRead] = '\0';

    std::map<int, Client>::iterator it = _clients.find(clientFd);
    if (it == _clients.end()) {
        return false;
    }

    std::string &clientBuffer = it->second.getBuffer();
    clientBuffer += buffer;

    std::size_t newlinePos = 0;
    while ((newlinePos = clientBuffer.find('\n')) != std::string::npos) {
        std::string line = clientBuffer.substr(0, newlinePos);
        clientBuffer.erase(0, newlinePos + 1);
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        if (!line.empty()) {
            processCommand(it->second, line);
        }
    }
    return true;
}
