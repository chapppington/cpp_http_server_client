#include "server.h"
#include "../utils/log.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string>

int Server::create_server(){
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
    addr.sin_port = htons(m_port); // this means we are using port 1337
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // this means we are using localhost 127.0.0.1. Loopback is a number for localhost.

    // 4. bind the socket to the address and port
    bind(server_fd, (sockaddr*)&addr, sizeof(addr));

    Log("yaaay we bound socket to our localhost:1337");

    // 5. listen for connections
    listen(server_fd, 10);

    Log("okay our server is now listening for connections... waitin for someone to connect...");

    return server_fd;
};

void Server::watch(int fd, bool (Server::*method)(int)) {
    m_event_loop.create_task(fd, [this, method](int ready_fd) {
        return (this->*method)(ready_fd);
    });
}

bool Server::accept_clients(int server_fd){
    // 9. if the server file descriptor is ready to be read, accept the connection.
    int client_fd = accept(server_fd, nullptr, nullptr);

    m_client_fds.push_back(client_fd);

    if (client_fd == -1) {
        return true;
    }

    // 11. log the client connected.
    Log("[" + std::to_string(client_fd) + "] client connected");

    // 12. send a greeting to the client.
    std::string greeting = "hello client plzzzz text me something brooooo\n";
    send(client_fd, greeting.c_str(), greeting.size(), 0);

    // 10. watch this client: the loop will call handle_client when the socket is ready to be read.
    watch(client_fd, &Server::handle_client_message);
    
    return true;
};

bool Server::handle_client_message(int client_socket_fd){
    char response[1024]{0};
    int n = recv(client_socket_fd, response, sizeof(response) - 1, 0);

    if (n <= 0) {
        Log("[" + std::to_string(client_socket_fd) + "] disconnected");
        close(client_socket_fd);
        return false;
    }

    if (response[n - 1] == '\n') {
        response[n - 1] = '\0';
    }

    Log("[" + std::to_string(client_socket_fd) + "] sent us some shit: " + response);

    return true;
};

bool Server::handle_server_command(int){
    std::string command;
    std::getline(std::cin, command);

    auto space = command.find(' ');
    std::string name = command.substr(0, space);
    std::string message = space == std::string::npos ? "" : command.substr(space + 1);

    if(name == "/quit"){
        stop();
        return false;
    }

    if (name == "/broadcast") {
        broadcast_message_to_all_clients(message + "\n");
        return true;
    }

    Log("unknown command: " + name);

    return true;
}

bool Server::broadcast_message_to_all_clients(std::string message){
    for(const auto& client_fd : m_client_fds){
        send_message_to_client(client_fd, message);
    }

    return true;
}

bool Server::send_message_to_client(int client_fd, std::string message){
    send(client_fd, message.c_str(), message.size(), 0);
    return true;
}

void Server::start(){
    if (m_server_socket_fd == -1) {
        Log("server socket fd is -1, cannot start server");
        return;
    }

    Log("starting server");

    watch(m_server_socket_fd, &Server::accept_clients);
    watch(STDIN_FILENO, &Server::handle_server_command);

    Log("server started");

    m_event_loop.run_forever();
};

void Server::stop(){
    Log("stopping server");

    shutdown(m_server_socket_fd, SHUT_RDWR);
    close(m_server_socket_fd);

    m_server_socket_fd = -1;

    m_client_fds.clear();
    m_event_loop.stop();

    Log("server stopped");
}