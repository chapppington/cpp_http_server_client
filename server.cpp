#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string>
#include <thread>

#include "log.h"

void handle_client(int client_fd) {
    Log("[" + std::to_string(client_fd) + "] client connected");

    std::string greeting = "hello client plzzzz text me something brooooo\n";
    send(client_fd, greeting.c_str(), greeting.size(), 0);

    while (true) {

        // 8. read from client
        char response[1024]{0};

        int n = recv(client_fd, response, sizeof(response) - 1, 0);

        if (n <= 0) {
            break;
        }

        if (response[n - 1] == '\n') {
            response[n - 1] = '\0';
        }

        Log("[" + std::to_string(client_fd) + "] sent us some shit: " + response);

        std::string response_message = "thank you for the message brooooo: i got it like this:\n";

        // 9. send response to client
        send(client_fd, response_message.c_str(), response_message.size(), 0);

    }

    Log("[" + std::to_string(client_fd) + "] disconnected");

    close(client_fd);

}

int create_server() {
    // 1. create socket file descriptor
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    Log("server fd: " + std::to_string(server_fd));

    // 2. set socket options so we won't have to wait for the port to be released

    // main reason to set this is to allow the server to restart without waiting for the port to be released
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));


    // 3. create address struct to tell compiler that we wait some localhost:8080 for connections
    sockaddr_in addr{}; // this is a struct that contains the address and port of the server

    addr.sin_family = AF_INET; // this means we are using IPv4
    addr.sin_port = htons(1337); // this means we are using port 1337
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // this means we are using localhost 127.0.0.1. Loopback is a number for localhost.

    // 4. bind the socket to the address and port
    bind(server_fd, (sockaddr*)&addr, sizeof(addr));

    Log("yaaay we bound socket to our localhost:1337");

    // 5. listen for connections
    listen(server_fd, 10);

    Log("okay our server is now listening for connections... waitin for someone to connect...");

    return server_fd;
}

void accept_connections(int server_fd) {
    while (true) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        std::thread(handle_client, client_fd).detach(); // make server handle multiple clients at the same time
    }
}

int main() {
    Log("starting server");

    int server_fd = create_server();

    accept_connections(server_fd);

    Log("ok im done, closing server");

    close(server_fd);
}