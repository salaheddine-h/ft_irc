#include "Parser.hpp"

#include <cctype>
#include <sstream>

namespace {
std::string toUpper(const std::string &value) {
    std::string out = value;
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = static_cast<char>(std::toupper(out[i]));
    }
    return out;
}
}

ParsedCommand Parser::parse(const std::string &raw) {
    ParsedCommand parsed;
    std::istringstream iss(raw);
    std::string token;

    if (!(iss >> token)) {
        return parsed;
    }
    parsed.command = toUpper(token);

    while (iss >> token) {
        if (!token.empty() && token[0] == ':') {
            std::string trailing = token.substr(1);
            std::string rest;
            std::getline(iss, rest);
            if (!rest.empty() && rest[0] == ' ') {
                rest.erase(0, 1);
            }
            if (!rest.empty()) {
                trailing += " " + rest;
            }
            parsed.args.push_back(trailing);
            break;
        }
        parsed.args.push_back(token);
    }
    return parsed;
}
