#include <iostream>
#include <string>
#include <cstring>
#include <io.h>
#include <vector>
#include <thread>
#include <chrono>
#include <csignal>
#include <atomic>
#include <winsock2.h>
#include <WS2tcpip.h>

std::atomic<bool> server_running{true};
SOCKET server_fd=INVALID_SOCKET;

void handle_shutdown_signal(int signal) {
    std::cout<<"Shutdown signal received. Shutting down...\n";
    server_running=false;
}

void handle_client(SOCKET client_fd) {
    std::cout<<"Client successfully connected on thread "<<std::this_thread::get_id()<<".\n";

    char buffer[1024];

    while(true) {
        int bytes_received=recv(client_fd,buffer,sizeof(buffer),0);
        if (bytes_received > 0) {
            if (std::string(buffer, bytes_received) == "bye") {
                std::cout << "Client on thread "<<std::this_thread::get_id()<<" requested disconnect.\n";
                break;
            }
        
            std::cout << "Client on thread "<<std::this_thread::get_id()<<" says:\n"
                      << std::string(buffer, bytes_received) << '\n';
        }
        else if (bytes_received == 0) {
            std::cout << "Client on thread "<<std::this_thread::get_id()<<" closed the connection.\n";
            break;
        }
        else {std::cerr<<"Receiving failed.\n"; break;}

        if (send(client_fd,buffer,bytes_received,0)==SOCKET_ERROR) {
            std::cerr<<"Failed to send bytesream.";
        }
        std::cout<<"Successfully sent bytes.\n";
    }

    shutdown(client_fd,SD_SEND);
    closesocket(client_fd);
}

int main() {
    std::signal(SIGINT,handle_shutdown_signal);

    //Init winsocket
    WSADATA wsadata;
    if (WSAStartup(MAKEWORD(2,2),&wsadata)!=0) {
        std::cerr<<"Failed to initialized Winsock!\n";
        return 1;
    }

    //1. Create a socket
    //AF_INET=IPv4, SOCK_STREAM=TCP, 0=default protocol
    server_fd=socket(AF_INET,SOCK_STREAM,0);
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


    std::vector<std::thread> client_threads;
    while(server_running) {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(server_fd, &readfds);

        timeval timeout;
        timeout.tv_sec = 5;
        timeout.tv_usec = 0;

        int result = select(
            0,
            &readfds,
            nullptr,
            nullptr,
            &timeout
        );

        if (result == SOCKET_ERROR) {
            std::cerr << "select() failed: "
                    << WSAGetLastError() << "\n";
            break;
        }

        if (result == 0) {
            // Timeout: no client arrived.
            continue;
        }

        if (FD_ISSET(server_fd,&readfds)) {
            sockaddr_in client_addr;
            int client_len=sizeof(client_addr);

            SOCKET client_fd=accept(server_fd,(struct sockaddr*)&client_addr,&client_len);
            if (client_fd==INVALID_SOCKET) {
                if (!server_running) break;

                std::cerr<<"Failed to accept client.\n";
                break;
            }

            client_threads.emplace_back(handle_client,client_fd);
        }
    }

    std::cout<<"Accept loop exited. Waiting for all clients to finish...\n";

    //Waiting for threads
    for (auto& t: client_threads) {
        if (t.joinable()) t.join();
    }

    //Cleanup
    closesocket(server_fd);
    WSACleanup();
    std::cout<<"All clients finished. Shutting down server cleanly...\n";

    return 0;
}