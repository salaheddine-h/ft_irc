# ft_irc

A lightweight IRC (Internet Relay Chat) server written in C++98, handling multiple clients and channels over TCP/IP.

## Overview

`ft_irc` is a custom IRC server built from scratch for the 42 curriculum. IRC is a text-based protocol that lets users connect to a server, join channels, and exchange messages in real time. The server uses sockets and `poll()` to handle multiple simultaneous client connections in a single process.

## Features

- TCP server accepting client connections
- Multiple simultaneous clients handled with `poll()` I/O multiplexing
- Authentication flow with `PASS`, `NICK`, and `USER`
- Channel management with `JOIN` and `PART`
- Direct and channel messaging via `PRIVMSG`
- Channel operator commands: `KICK`, `INVITE`, `TOPIC`, and `MODE`

## Tech Stack

- C++98
- TCP/IP sockets
- `poll()` for I/O multiplexing
- Makefile build system

## Build / Run

```bash
make
./ircserv <port> <password>
```

Example:

```bash
./ircserv 6667 password
```

Then connect with any IRC client (for example HexChat or WeeChat) to the chosen port, using the same password. Other Makefile targets: `make clean`, `make fclean`, and `make re`.

## Project Structure

```text
.
├── Makefile
├── include/    # Header files
└── src/        # Server, client, channel, parser and command handling
```

- **Server (networking):** accepts TCP connections, manages sockets, and drives the polling loop.
- **Client:** represents a connected user and tracks registration/authentication state.
- **Channel:** manages channel membership, broadcasting, and channel-level behavior.
- **Parser:** interprets raw IRC command lines into structured command data.
- **Command handler:** dispatches parsed commands (`PASS`, `NICK`, `USER`, `JOIN`, `PRIVMSG`, etc.) to server logic.

## What I Learned

- How TCP/IP socket programming works in practice (bind, listen, accept, send/receive)
- Handling many clients in one process with non-blocking I/O and `poll()`
- Designing a protocol parser and a command dispatch system
- Managing shared state (clients and channels) safely in C++98

## Author

**Salaheddine Hali** — 1337 Coding School (42 Network)

- Portfolio: https://salaheddine-hali.pages.dev
- LinkedIn: https://www.linkedin.com/in/salaheddine-hali
