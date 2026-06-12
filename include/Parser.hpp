#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <vector>

struct ParsedCommand 
{
    std::string command;
    std::vector<std::string> args;
};

class Parser 
{
    public:
        static ParsedCommand parse(const std::string &raw);
};

#endif