#include "Client.hpp"

Client::Client() : _fd(-1), _registered(false) {}

Client::Client(int fd) : _fd(fd), _registered(false) {}

int Client::getFd() const {
    return _fd;
}

const std::string &Client::getNickname() const {
    return _nickname;
}

const std::string &Client::getUsername() const {
    return _username;
}

std::string &Client::getBuffer() {
    return _buffer;
}

const std::string &Client::getBuffer() const {
    return _buffer;
}

bool Client::isRegistered() const {
    return _registered;
}

void Client::setNickname(const std::string &nickname) {
    _nickname = nickname;
}

void Client::setUsername(const std::string &username) {
    _username = username;
}

void Client::setRegistered(bool registered) {
    _registered = registered;
}
