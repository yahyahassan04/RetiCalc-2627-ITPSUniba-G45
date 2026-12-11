:::writing{variant="document" id="58321"}
# Reti di Calcolatori – Laboratory Assignments

**Student:** Yahya HG Nasrallah  
**Group:** G45  
**Course:** Reti di Calcolatori  
**Operating System:** Windows 11  
**Programming Language:** C  
**IDE:** Eclipse IDE for C/C++ Developers

## Projects

### TCP Client/Server
- `clientTCP_G45` – TCP client.
- `serverTCP_G45` – TCP server.

The client connects to the server and sends three integers (`n1`, `n2`, and `n3`). The server calculates:

`res = n1 + n2 - n3`

If the result is `100`, the server sends `QUIT` to the client. Otherwise, it sends the calculated result. The server remains listening for new connections.

### UDP Client/Server
- `clientUDP_G45` – UDP client.
- `serverUDP_G45` – UDP server.

The client sends an initial message to the server and receives a response. The user can then enter strings, which are sent to the server and returned in modified form. The client can terminate the session by entering an empty line.

## Compilation and Execution

Compile and run the client and server projects using Eclipse IDE for C/C++ Developers.

Start the server before running its corresponding client.

The TCP project uses TCP sockets, while the UDP project uses UDP sockets.

## Repository Contents

The repository contains the C source files for the TCP and UDP client/server projects.

:::
