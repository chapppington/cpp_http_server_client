#include "event_loop.h"

#include <sys/select.h>

void EventLoop::create_task(int fd, std::function<bool(int)> handler) {
    // 1. store the file descriptor and the function to call when it is ready to be read.
    m_tasks.push_back(Task{fd, std::move(handler)});
}

void EventLoop::run_forever() {
    while (m_running) {
        int max_fd = prepare_fds();
        wait_for_events(max_fd);
        process_ready_tasks();
    }
}

void EventLoop::stop() {
    m_running = false;
}

int EventLoop::prepare_fds() {
    // zero out file descriptors set
    FD_ZERO(&m_read_fds); 

    // create max_fd variable so select will not iterate through 256 process descriptors every tick, will do only max_fd + 1
    int max_fd = 0;

    // add tasks file descriptors to our descriptors set (struct with array)
    for (const Task& task : m_tasks) {

        // add fd to set so we can watch it using select syscall
        FD_SET(task.fd, &m_read_fds);

        // if there is new fd increase maximum count value
        if (task.fd > max_fd) {
            max_fd = task.fd; // maximum will equal last added descriptor to our set
        }
    }

    return max_fd;
}

void EventLoop::wait_for_events(int max_fd) {
    select(max_fd + 1, &m_read_fds, nullptr, nullptr, nullptr);
}

void EventLoop::process_ready_tasks() {

    // for each task
    for (size_t i = 0; i < m_tasks.size();) {

        // get task's file descritor
        int fd = m_tasks[i].fd;

        // if its not ready skip it
        if (!FD_ISSET(fd, &m_read_fds)) {
            i++;
            continue;
        }

        // then if its ready 

        // we need to copy handler cus it can call create_task() and reallocate memory of m_tasks
        std::function<bool(int)> handler = m_tasks[i].handler;

        // call task's function which we wanted as task
        bool keep = handler(fd);

        // if the handler is done with this file descriptor, remove it's task from the list. Basically means do we need to keep this task in loop or not.
        // when our function which we created as task will return false then it will be removed from event loop.
        if (!keep) {
            // remove finished task from our tasks vector
            m_tasks.erase(m_tasks.begin() + i);
            // and move on to next one
            continue;
        }

        i++;
    }
}

