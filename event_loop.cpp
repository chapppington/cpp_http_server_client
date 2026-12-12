#include "event_loop.h"

#include <sys/select.h>

void EventLoop::create_task(int fd, std::function<bool(EventLoop&, int)> handler) {
    // 1. store the file descriptor and the function to call when it is ready to be read.
    tasks.push_back(Task{fd, std::move(handler)});
}

void EventLoop::run_forever() {
    // okay this is how real gangsters make event loop with c++ using select system call.

    while (true) {
        // 2. create a file descriptor set
        fd_set read_fds; // fd_set is a struct with 32 bits integer array.

        // 3. zero out the file descriptor set
        FD_ZERO(&read_fds);

        // 5. initialize the maximum file descriptor. select needs the highest file descriptor it should watch.
        int max_fd = 0;

        // 6. add every task file descriptor to the file descriptor set
        for (const Task& task : tasks) {
            FD_SET(task.fd, &read_fds); // add file descriptor to the file descriptor set.

            if (task.fd > max_fd) {
                // the client file descriptor is always higher than the server file descriptor. (server is 3, first client will be 4, etc.)
                // So we need to increment the max_fd to the highest file descriptor.
                // So we can track all the file descriptors.
                max_fd = task.fd;
            }
        }

        // so now we have a fd_set with server and client file descriptors and we know the highest file descriptor value.

        // 7. pass the file descriptor set to the select system call.
        // first argument is the highest file descriptor value + 1. why we passing it? because select system call needs to know the highest file descriptor to watch. why it needs to know it?
        // second argument is the file descriptor set to watch.
        // third argument is the file descriptor set to watch for write operations.
        // fourth argument is the file descriptor set to watch for error operations.
        // fifth argument is the timeout. (nullptr means no timeout and infinite wait)
        select(max_fd + 1, &read_fds, nullptr, nullptr, nullptr); // select system call will block the program until one of the file descriptors is ready to be read.

        // 13. check if any of the file descriptors are ready to be read.
        for (size_t i = 0; i < tasks.size();) {
            // 14. get the file descriptor.
            int fd = tasks[i].fd;

            // 15. check if the file descriptor is ready to be read.
            if (!FD_ISSET(fd, &read_fds)) {
                // 16. if the file descriptor is not ready to be read, skip to the next file descriptor.
                i++;
                continue;
            }

            // copy: handler may create_task and reallocate tasks
            // 17. handle the ready file descriptor.
            std::function<bool(EventLoop&, int)> handler = tasks[i].handler;
            
            // thats why each handler should have first argument as EventLoop& and second argument as the ready file descriptor.
            bool keep = handler(*this, fd);

            if (!keep) {
                // 18. if the handler is done with this socket, remove it from the list.
                tasks.erase(tasks.begin() + i);
                continue;
            }

            // 19. increment the index to check the next file descriptor.
            i++;
        }
    }
}
