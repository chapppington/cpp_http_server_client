simple async c++ tcp server client example using select syscall (python like async) (in future maybe there will be custom http or something)

main.cpp - init a server and call start method

client - TODO - make cpp client

event_loop - wrapper around select syscall so server can handle multiple clients at the same time

server - server header and implementation using event loop