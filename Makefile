.PHONY: server client

server:
	g++ -Wall -Wextra ./server/server.cpp main.cpp ./event_loop/event_loop.cpp -o ./bin/server && ./bin/server
client:
	g++ -Wall -Wextra ./client/client.cpp -o ./bin/client && ./bin/client