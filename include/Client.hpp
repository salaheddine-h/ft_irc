#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>

class Client 
{
    public:
    
        Client();
        explicit Client(int fd);

        int getFd() const;
        const std::string &getNickname() const;
        const std::string &getUsername() const;
        std::string &getBuffer();
        const std::string &getBuffer() const;
        bool isRegistered() const;

        void setNickname(const std::string &nickname);
        void setUsername(const std::string &username);
        void setRegistered(bool registered);

    private:
        int _fd;
        std::string _nickname;
        std::string _username;
        std::string _buffer;
        bool _registered;
};

#endif