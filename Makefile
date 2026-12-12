.PHONY: server client

server:
	g++ -Wall -Wextra server.cpp -o ./bin/server && ./bin/server
client:
	g++ -Wall -Wextra client.cpp -o ./bin/client && ./bin/client