CC=g++
CFLAGS=-std=c++11 -O2
LIBS=-lwebsocketpp -lasio -lcurl -lpthread

all: discord_collector

discord_collector: main.cpp websocket_client.cpp utils.cpp
	$(CC) $(CFLAGS) -o discord_collector main.cpp websocket_client.cpp utils.cpp $(LIBS)

clean:
	rm -f discord_collector