#include "Server.hpp"

void printUsage(const char* programName) 
{
    std::cerr << "Usage: " << programName << " <port> <password>" << std::endl;
    std::cerr << "  port     - Port number on which the IRC server will listen (1024-65535)" << std::endl;
    std::cerr << "  password - Password required for clients to connect to the server" << std::endl;
}

int main(int argc, char **argv) 
{
    if (argc != 3) 
    {
        printUsage(argv[0]);
        return 1;
    }

    std::cout<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"<<std::endl;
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
        std::cerr << "Error: Invalid port" << std::endl;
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
