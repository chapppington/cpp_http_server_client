#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string>

#include "event_loop.h"
#include "log.h"

bool handle_client(EventLoop&, int client_fd) {
    char response[1024]{0};
    int n = recv(client_fd, response, sizeof(response) - 1, 0);

    if (n <= 0) {
        Log("[" + std::to_string(client_fd) + "] disconnected");
        close(client_fd);
        return false;
    }

    if (response[n - 1] == '\n') {
        response[n - 1] = '\0';
    }

    Log("[" + std::to_string(client_fd) + "] sent us some shit: " + response);

    std::string response_message = "thank you for the message brooooo: i got it like this:\n";
    send(client_fd, response_message.c_str(), response_message.size(), 0);
    return true;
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

bool accept_clients(EventLoop& loop, int server_fd) {
    // 9. if the server file descriptor is ready to be read, accept the connection.
    int client_fd = accept(server_fd, nullptr, nullptr);

    if (client_fd == -1) {
        return true;
    }

    // 11. log the client connected.
    Log("[" + std::to_string(client_fd) + "] client connected");

    // 12. send a greeting to the client.
    std::string greeting = "hello client plzzzz text me something brooooo\n";
    send(client_fd, greeting.c_str(), greeting.size(), 0);

    // 10. watch this client: the loop will call handle_client when the socket is ready to be read.
    loop.create_task(client_fd, handle_client);
    
    return true;
}

void start_server(EventLoop& loop) {
    Log("starting server");

    int server_fd = create_server();

    loop.create_task(server_fd, accept_clients);
}

int main() {
    EventLoop loop;

    start_server(loop);

    loop.run_forever();

    Log("ok im done, closing server");

    return 0;
}
