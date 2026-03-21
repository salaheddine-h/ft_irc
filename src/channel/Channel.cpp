#include "Channel.hpp"
#include "Server.hpp"

Channel::Channel() {}

Channel::Channel(const std::string &name) : _name(name) {}

const std::string &Channel::getName() const {
    return _name;
}

const std::set<int> &Channel::getUsers() const {
    return _users;
}

void Channel::addUser(int fd) {
    _users.insert(fd);
}

void Channel::removeUser(int fd) {
    _users.erase(fd);
}

bool Channel::hasUser(int fd) const {
    return _users.find(fd) != _users.end();
}

void Channel::broadcast(Server &server, const std::string &message, int exceptFd) const {
    std::set<int>::const_iterator it = _users.begin();
    for (; it != _users.end(); ++it) {
        if (*it == exceptFd) {
            continue;
        }
        server.sendToClient(*it, message);
    }
}
