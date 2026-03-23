#include "Server.hpp"

#include <cstdlib>
#include <iostream>

int main(int argc, char **argv) 
{
    if (argc != 3) 
    {
        std::cerr << "Usage: " << argv[0] << " <port> <password>" << std::endl;
        return 1;
    }
    // const int port = std::atoi(argv[1]);
    // //this 655335 is range ports category private/Dynamic ports
    // if (port <= 0 || port > 65535) 
    // {
    //     std::cerr << "Invalid port" << std::endl;
    //     return 1;
    // }
    char *end;
    long port_long = std::strtol(argv[1], &end, 10);
    //I use strtol to detect invalid characters and avoid undefined behavior from atoi.
    if (*end != '\0' || port_long <= 0 || port_long > 65535)
    {
        std::cerr << "Invalid port" << std::endl;
        return 1;
    }
    int port = static_cast<int>(port_long);
    std::string password = argv[2];
    if (password.empty())
    {
        std::cerr << "Password cannot be empty" << std::endl;
        return 1;
    }
    try 
    {
        Server server(port, password);
        server.run();
    }
    catch (const std::exception &e) 
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
