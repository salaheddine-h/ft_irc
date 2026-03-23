#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <set>
#include <string>

class Server;

class Channel 
{
    private:
        std::string _name;
        std::set<int> _users;
    
    public:
        Channel();
        explicit Channel(const std::string &name);

        const std::string &getName() const;
        const std::set<int> &getUsers() const;

        void addUser(int fd);
        void removeUser(int fd);
        bool hasUser(int fd) const;
        void broadcast(Server &server, const std::string &message, int exceptFd) const;
};

#endif