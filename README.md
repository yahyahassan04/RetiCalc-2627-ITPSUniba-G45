# Reti di Calcolatori – TCP Assignment

**Student:** Yahya HG Nasrallah  
**Group:** G45  
**Course:** Reti di Calcolatori  
**Assignment:** TCP Client/Server using C  
**Operating System:** Windows 11  
**Programming Language:** C  
**IDE:** Eclipse IDE for C/C++ Developers  

## Projects

- `clientTCP_G45` – TCP client.
- `serverTCP_G45` – TCP server.

## Description

The application implements a TCP client/server communication system.

The server listens for incoming client connections. The client connects to the server and sends three integers (`n1`, `n2`, and `n3`). The server calculates:

`res = n1 + n2 - n3`

If the result is `100`, the server sends `QUIT` to the client. Otherwise, it sends the calculated result. The server remains listening for new connections.

## Compilation and Execution

Compile and run the server and client projects using Eclipse IDE for C/C++ Developers. Start the server before running the client.

The client and server communicate using TCP sockets.
