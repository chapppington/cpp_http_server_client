#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string>

#include "log.h"

int main() {
    Log("starting server");

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    Log("server fd: " + std::to_string(server_fd));


    Log("closing server");

    close(server_fd);

    
}