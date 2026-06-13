# Chapter 1: Basic TCP server-client.
## 1. Server:
- Build Socket Class.
    - The socket holds resources so the Socket class needs to be configured:
        Constructor{}
        ~Destructor{}
        Ban Constructor Initialization - Socket B{Socket A}
        Ban Constructor Assignment - Socket B = Socket A
        Configure move constructor - Socket B {std::move(Socket A)} -> SocketB.fd_ = SocketA.fd_ and SocketA.fd_ = -1
        Configure move assignment - Socket B = std::move(socket A) -> SocketB.fd_ = SocketA.fd_ and SocketA.fd_ = -1
- Build Logging Utilities (Error and Regular messages)
- Create a Listening Socket.
- Bind the Listening Socket to a Port (1234) and IPv4 address.
- Accept Client Request.
    Accept 1 Client Request.
    Create ClientSocket for that specific client.
    Log the new client IP address.
- Handle Client Request. 
    Pull One client message from Client socket.
    Log the client message.
    Generate response.
    Send message back to client.

## 2. Client:
- Create a Client Socket. 
- Connect the client Socket to Server Socket (IPv4 address + Port 1234).
- Accept user's input.
- Send message to server.
- Logging the response from server.

