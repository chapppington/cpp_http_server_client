#pragma once 
#include "../event_loop/event_loop.h"
#include <vector>
#include <string>


class Server {
private:
    int m_port {1337};
    int m_server_socket_fd {-1};
    std::vector<int> m_client_fds;
    EventLoop m_event_loop;

    int create_server();
    bool accept_clients(int server_fd);
    bool handle_client_message(int client_socket_fd);
    bool handle_server_command(int fd);
    bool send_message_to_client(int client_fd, std::string message);
    bool broadcast_message_to_all_clients(std::string message);
    void watch(int fd, bool (Server::*method)(int));

public:
    Server(int port) : m_port(port){
        m_event_loop = EventLoop();
        m_server_socket_fd = create_server();
    };
    void start();
    void stop();
};