#include "server.h"
#include "log.h"

int main() {
    Server server(1337);

    server.start();

    Log("program ended, server stopped");

    return 0;
}
