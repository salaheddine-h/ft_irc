    #include "Server.hpp"

    bool Server::run() 
    {
        if (!initSocket()) {
            return false;
        }

        _running = true;

        pollfd serverPollFd;
        serverPollFd.fd = _serverFd;
        serverPollFd.events = POLLIN;
        serverPollFd.revents = 0;
        
        _pollFds.push_back(serverPollFd);

        std::cout << "ft_irc listening on port " << _port << std::endl;

        while (_running) 
        {
            if (poll(&_pollFds[0], _pollFds.size(), -1) < 0) 
            {
                std::cerr << "poll() failed" << std::endl;
                return false; // 👈 IMPORTANT
            }

            std::vector<int> disconnected;

            for (std::size_t i = 0; i < _pollFds.size(); ++i) 
            {
                pollfd &current = _pollFds[i];

                if (current.revents == 0)
                    continue;

                if (current.fd == _serverFd && (current.revents & POLLIN)) 
                {
                    acceptNewClients();
                    continue;
                }

                if (current.revents & (POLLHUP | POLLERR | POLLNVAL)) 
                {
                    disconnected.push_back(current.fd);
                    continue;
                }

                if (current.revents & POLLIN) 
                {
                    if (!handleClientData(current.fd))
                        disconnected.push_back(current.fd);
                }
            }

            for (std::size_t i = 0; i < disconnected.size(); ++i)
                removeClient(disconnected[i]);
        }

        return true; 
    }