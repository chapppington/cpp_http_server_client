#include "./server/server.h"
#include "./utils/log.h"

int main() {
    Server server(1337);

    server.start();

    Log("program ended, server stopped");

    return 0;
}
