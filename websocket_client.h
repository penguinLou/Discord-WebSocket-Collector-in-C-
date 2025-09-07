#ifndef WEBSOCKET_CLIENT_H
#define WEBSOCKET_CLIENT_H

#include <websocketpp/config/asio_no_tls_client.hpp>
#include <websocketpp/client.hpp>
#include <string>
#include <vector>

typedef websocketpp::client<websocketpp::config::asio_client> client_t;
using websocketpp::lib::placeholders::_1;
using websocketpp::lib::placeholders::_2;
using websocketpp::lib::bind;

class WebSocketClient {
private:
    client_t m_client;
    std::string m_token;
    std::string m_guild_id;
    std::string m_proxy_url;
    std::string m_data_file;
    bool m_running = true;

    void on_message(websocketpp::connection_hdl hdl, client_t::message_ptr msg);
    void on_close(websocketpp::connection_hdl hdl);

public:
    WebSocketClient(const std::string& token, const std::string& guild_id, const std::string& proxy_url, const std::string& data_file);
    void run();
    void saveUsers(const std::vector<std::string>& usernames);
    void fetchAndSaveMembers();
    ~WebSocketClient();
};

#endif // WEBSOCKET_CLIENT_H