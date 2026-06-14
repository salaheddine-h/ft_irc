#include "Server.hpp"

void printUsage(const char* programName) 
{
    std::cerr << "Usage: " << programName << " <port> <password>" << std::endl;
    std::cerr << "  port     - Port number on which the IRC server will listen (1024-65535)" << std::endl;
    std::cerr << "  password - Password required for clients to connect to the server" << std::endl;
}


long ft_strtol(const char *str, char **endptr)
{
    long result = 0;
    int sign = 1;

    while (std::isspace(*str))
        str++;

    if (*str == '-' || *str == '+')
    {
        if (*str == '-')
            sign = -1;
        str++;
    }

    while (std::isdigit(*str))
    {
        result = result * 10 + (*str - '0');
        str++;
    }

    if (endptr != NULL)
        *endptr = (char *)str;
    return result * sign;
}

int main(int argc, char **argv) 
{
    if (argc != 3) 
        return (printUsage(argv[0]), 1);

    char *end;
    long port_long = ft_strtol(argv[1], &end);

    if (argv[1] == end || *end != '\0' || port_long < 1024 || port_long > 65535)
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
    else if(password.size() >= 64)
    {
        std::cerr << "Error: Password too long" << std::endl;
        std::cerr << "Whiteout any crash llah irdi 3la waldi" << std::endl;
        return(1);
    }

    Server server(port, password);

    if (!server.run())
    {
        std::cerr << "Error: Server stopped unexpectedly" << std::endl;
        return 1;
    }
    return 0;
}