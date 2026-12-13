#pragma once

#include <functional>
#include <vector>

class EventLoop {
public:
    // handler is called with the ready fd.
    // return true to keep waiting on this socket, false to drop it.
    void create_task(int fd, std::function<bool(int)> handler);
    void run_forever();
    void stop();

private:
    struct Task {
        int fd;
        std::function<bool(int)> handler;
    };

    std::vector<Task> tasks;
    bool m_running {true};
};
