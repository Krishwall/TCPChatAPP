# TCP Chat App

A small command-line chat application written in C++ using Windows Winsock. The project contains a TCP server and client that exchange messages over port `8080`.

## Features

- TCP client/server communication
- Localhost chat using `127.0.0.1`
- Simple command-line interface
- Separate server and client executables

## Requirements

- Windows 10 or later
- Git
- A C++ compiler with Winsock support

The commands below use [MSYS2](https://www.msys2.org/) with the UCRT64 environment and `g++`. Install the compiler from an MSYS2 UCRT64 terminal if needed:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
```

## Clone

Replace `<repository-url>` with this repository's Git URL:

```bash
git clone https://github.com/Krishwall/TCPChatAPP
cd TCPChatAPP
```

## Build

From an MSYS2 UCRT64 terminal, run:

```bash
g++ tcpserver.cpp -o tcpserver.exe -lws2_32
g++ tcpclient.cpp -o tcpclient.exe -lws2_32
```

This creates `tcpserver.exe` and `tcpclient.exe` in the project directory. The `-lws2_32` option links the Windows Winsock library.

## Run

Open two terminals in the project directory.

### 1. Start the server

```bash
./tcpserver.exe
```

You should see:

```text
Server listening on port 8080...
```

### 2. Start the client

In the second terminal:

```bash
./tcpclient.exe
```

Once connected, type a message and press Enter. The client sends the message to the server, and the server can reply from its terminal. Type `exit` in the client to disconnect.

## Using Visual Studio Code

If `g++` is available on your `PATH`, open either `.cpp` file and run the default **C/C++: g++.exe build active file** task. The task creates an executable next to the active source file. Start the server executable first, then start the client executable from a separate terminal.

## Configuration

The port and server address are currently defined in the source code:

- Server port: `8080` in `tcpserver.cpp`
- Client address: `127.0.0.1` in `tcpclient.cpp`

To chat between different computers, update the client address to the server computer's local IP address and allow inbound TCP traffic on port `8080` in Windows Firewall.

## Current limitations

- The server accepts one client connection at a time.
- The client and server communicate in alternating turns.
- There is no authentication, encryption, or message history.
- Both programs currently assume a Windows environment because they use Winsock headers and APIs.

## License

No license has been specified for this project.
