#include "websocket_client.h"
#include "utils.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <thread>
#include <chrono>

using json = nlohmann::json;

void WebSocketClient::on_message(websocketpp::connection_hdl hdl, client_t::message_ptr msg) {
    try {
        auto payload = msg->get_payload();
        auto event = json::parse(payload);
        if (event["op"] == 10) {
            int heartbeat_interval = event["d"]["heartbeat_interval"];
            std::thread heartbeat_thread([this, hdl, heartbeat_interval]() {
                while (m_running) {
                    m_client.send(hdl, json{{"op", 1}, {"d", "heartbeat"}}.dump(), websocketpp::frame::opcode::text);
                    std::this_thread::sleep_for(std::chrono::milliseconds(heartbeat_interval));
                }
            });
            heartbeat_thread.detach();
            json identify = {
                {"op", 2},
                {"d", {
                    {"token", m_token},
                    {"intents", 513},
                    {"properties", {{"$os", "linux"}, {"$browser", "custom"}, {"$device", "custom"}}}
                }}
            };
            m_client.send(hdl, identify.dump(), websocketpp::frame::opcode::text);
        } else if (event["t"] == "READY") {
            std::cout << "Ready to receive events." << std::endl;
        } else if (event["t"] == "GUILD_CREATE") {
            if (event["d"]["id"] == m_guild_id) {
                auto members = event["d"]["members"];
                std::vector<std::string> usernames;
                for (auto& el : members.items()) {
                    usernames.push_back(el.value()["user"]["username"]);
                }
                saveUsers(usernames, m_data_file);
            }
        } else if (event["t"] == "GUILD_MEMBER_ADD" || event["t"] == "GUILD_MEMBER_REMOVE") {
            if (event["d"]["guild_id"] == m_guild_id) {
                fetchAndSaveMembers(m_token, m_guild_id, m_proxy_url, m_data_file);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error handling message: " << e.what() << std::endl;
    }
}

void WebSocketClient::on_close(websocketpp::connection_hdl hdl) {
    std::cout << "Connection closed, attempting to reconnect..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(5));
    run();
}

WebSocketClient::WebSocketClient(const std::string& token, const std::string& guild_id, const std::string& proxy_url, const std::string& data_file)
    : m_token(token), m_guild_id(guild_id), m_proxy_url(proxy_url), m_data_file(data_file) {
    m_client.init_asio();
    m_client.set_access_channels(websocketpp::log::alevel::all);
    m_client.clear_access_channels(websocketpp::log::alevel::frame_payload);
    m_client.set_message_handler(bind(&WebSocketClient::on_message, this, ::_1, ::_2));
    m_client.set_close_handler(bind(&WebSocketClient::on_close, this, ::_1));
}

void WebSocketClient::run() {
    websocketpp::lib::error_code ec;
    client_t::connection_ptr con = m_client.get_connection("wss://gateway.discord.gg/?v=10&encoding=json", ec);
    if (ec) {
        std::cout << "Error connecting: " << ec.message() << std::endl;
        return;
    }
    m_client.connect(con);
    m_client.run();
}

void WebSocketClient::saveUsers(const std::vector<std::string>& usernames) {
    saveUsers(usernames, m_data_file);
}

void WebSocketClient::fetchAndSaveMembers() {
    fetchAndSaveMembers(m_token, m_guild_id, m_proxy_url, m_data_file);
}

WebSocketClient::~WebSocketClient() {
    m_running = false;
}