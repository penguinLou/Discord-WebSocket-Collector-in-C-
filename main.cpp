#include "websocket_client.h"
#include <thread>
#include <chrono>

int main() {
    extern std::string TOKEN;
    extern std::string GUILD_ID;
    extern std::string PROXY_URL;
    extern std::string DATA_FILE;

    WebSocketClient client(TOKEN, GUILD_ID, PROXY_URL, DATA_FILE);
    std::thread ws_thread(&WebSocketClient::run, &client);

    while (true) {
        std::this_thread::sleep_for(std::chrono::minutes(20));
        client.fetchAndSaveMembers();
    }

    ws_thread.join();
    return 0;
}