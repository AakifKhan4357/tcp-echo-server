#include <iostream>
#include <string>
#include <cstring>
#include <io.h>
#include <winsock2.h>
#include <WS2tcpip.h>

void handle_client(SOCKET client_fd) {
    std::cout<<"Client successfully connected.\n";

    char buffer[1024];

    while(true) {
        int bytes_received=recv(client_fd,buffer,sizeof(buffer),0);
        if (bytes_received>0) {
            if (std::string(buffer,bytes_received)=="bye") { send(client_fd,buffer,bytes_received,0); break; }
            buffer[bytes_received]='\0';
            std::cout<<"Client says:\n"<<std::string(buffer,bytes_received)<<'\n';
        }
        else if (bytes_received==0) {std::cout<<"Client says nothing.\n";}
        else {std::cerr<<"Receiving failed.\n";}

        if (send(client_fd,buffer,bytes_received,0)==SOCKET_ERROR) {
            std::cerr<<"Failed to send bytesream.";
        }
        std::cout<<"Successfully sent bytes.\n";
    }

    shutdown(client_fd,SD_SEND);
    closesocket(client_fd);
    std::cout<<"Client disconnected.\n";
}

int main() {
    //Init winsocket
    WSADATA wsadata;
    if (WSAStartup(MAKEWORD(2,2),&wsadata)!=0) {
        std::cerr<<"Failed to initialized Winsock!\n";
        return 1;
    }

    //1. Create a socket
    //AF_INET=IPv4, SOCK_STREAM=TCP, 0=default protocol
    SOCKET server_fd=socket(AF_INET,SOCK_STREAM,0);
    if (server_fd==INVALID_SOCKET) {
        std::cerr<<"Failed to create socket!\n";
        WSACleanup();
        return 1;
    }

    //2. Defining IP and Port to bind to server socket
    sockaddr_in server_addr;
    std::memset(&server_addr,0,sizeof(server_addr)); //Fill with zeroes
    server_addr.sin_family=AF_INET; //Use IPv4 like 192.168.2.5
    server_addr.sin_addr.s_addr=INADDR_ANY; //Listen to any ip addresses on this machine
    server_addr.sin_port=htons(8080);

    //Cast the specific sockaddr_in to the sockaddr pointer type
    if (bind(server_fd,(struct sockaddr*)&server_addr,sizeof(server_addr))==SOCKET_ERROR) {
        std::cerr<<"Binding failed!\n";
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    //3. Listen for incoming connections
    //The 5 is the backlog: how many clients can wait in line before we start rejecting them
    if (listen(server_fd,5)==SOCKET_ERROR) {
        std::cerr<<"Listen failed!\n";
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }
    std::cout<<"Server is listening on port 8080...\n";

    while(true) {
        sockaddr_in client_addr;
        int client_len=sizeof(client_addr);

        SOCKET client_fd=accept(server_fd,(struct sockaddr*)&client_addr,&client_len);
        if (client_fd==INVALID_SOCKET) {
            std::cerr<<"Failed to accept client.";
            break;
        }

        handle_client(client_fd);
    }

    closesocket(server_fd);
    //closesocket(client_fd);
    WSACleanup();
    std::cout<<"Server shut down\n";

    return 0;
}