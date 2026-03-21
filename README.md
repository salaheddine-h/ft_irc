# ft_irc

`ft_irc` is a lightweight IRC (Internet Relay Chat) server written in C++98.
IRC is a text-based protocol that allows users to connect to a server, join channels, and exchange messages in real time.
This project implements a custom IRC server using sockets and `poll` to handle multiple simultaneous client connections.

## Features

- TCP server for client connections.
- Multiple client support using `poll`.
- Authentication flow with `PASS`, `NICK`, and `USER`.
- Channel management with `JOIN` and `PART`.
- Direct and channel messaging via `PRIVMSG`.

## Architecture

- **Server (networking):** Accepts TCP connections, manages sockets, and drives the polling loop.
- **Client class:** Represents connected users, stores state, and tracks registration/authentication info.
- **Channel class:** Manages channel membership, broadcasting, and channel-level behavior.
- **Parser:** Interprets raw IRC command lines into structured command data.
- **Command handler:** Dispatches parsed commands (`PASS`, `NICK`, `USER`, `JOIN`, `PRIVMSG`, etc.) to server logic.

## Build

```bash
make
```

## Run

```bash
./ircserv <port> <password>
```

Example:

```bash
./ircserv 6667 secretpass
```

## Connect With nc

```bash
nc localhost 6667
```

## Example IRC Commands

```text
PASS secretpass
NICK alice
USER alice 0 * :Alice Example
JOIN #general
PRIVMSG #general :Hello everyone!
```

## Project Structure

- `include/`: Header files for core classes (`Server`, `Client`, `Channel`, `Parser`, `Command`).
- `src/main.cpp`: Entry point and server startup.
- `src/server/`: Networking, polling, and server lifecycle.
- `src/client/`: Client state and behavior.
- `src/channel/`: Channel management logic.
- `src/parser/`: IRC message parsing.
- `src/commands/`: Command handling implementations.
- `src/utils/`: Utility helpers.
- `Makefile`: Build rules.

## Authors

- Author 1: [Your Name](https://github.com/your-username)
- Author 2: [Your Name](https://github.com/your-username)
