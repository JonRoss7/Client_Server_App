# Client_Server_App

A simple client-server application suite in C and C++ for local network communication and testing, including a DoS simulation tool.

## Structure

- `server.c` / `server.cpp`: TCP server implementations in C and C++.
- `client.c` / `client.cpp`: TCP client implementations in C and C++.
- `DoS.c`: Safe local DoS simulation tool for stress-testing the server.
- Other files: May include shutdown clients or alternate implementations.

## Building

Compile with gcc/g++:

```bash
gcc server.c -o server
gcc client.c -o client
g++ server.cpp -o server_cpp
g++ client.cpp -o client_cpp
gcc DoS.c -o DoS
```

## Usage

### Start the server

```bash
./server
```
or
```bash
./server_cpp
```

### Run a client

```bash
./client
```
or
```bash
./client_cpp
```

### DoS Simulation

```bash
./DoS <port> <max_connections> <hold_seconds>
# Example:
./DoS 8080 200 30
```
- Only connects to localhost (127.0.0.1)
- Use for controlled local testing only

## Features

- Handles multiple clients using forked processes.
- Demonstrates basic TCP socket programming in C and C++.
- Includes a safe DoS simulation for server robustness testing.

## Notes

- All communication is local (127.0.0.1).
- For educational and testing purposes only.
- Requires a POSIX-compliant system (Linux, macOS).