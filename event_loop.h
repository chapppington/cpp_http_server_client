#pragma once

#include <functional>
#include <vector>

class EventLoop {
public:
    // handler returns true to keep waiting on this socket, false to drop it.
    // the loop passes itself in, so the handler can register new tasks.
    void create_task(int fd, std::function<bool(EventLoop&, int)> handler);
    void run_forever();

private:
    struct Task {
        int fd;
        std::function<bool(EventLoop&, int)> handler;
    };

    std::vector<Task> tasks;
};
