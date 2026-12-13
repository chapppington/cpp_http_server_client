#pragma once

#include <functional>
#include <vector>
#include <sys/select.h>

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

    int prepare_fds();
    void wait_for_events(int max_fd);
    void process_ready_tasks();

    std::vector<Task> m_tasks; // dynamic array with Tasks structs
    fd_set m_read_fds; // fd_set is a struct with 32 bits integer array.

    bool m_running {true};
};
