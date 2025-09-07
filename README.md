# Discord WebSocket Collector in C++

This C++ program connects directly to the Discord WebSocket Gateway and collects usernames from a specific guild (Farvahar). It supports real-time event handling, Socks5 proxy, and data storage in JSON.

## Features
- Direct WebSocket connection to Discord without using official bot libraries.
- Handles events like GUILD_MEMBER_ADD and GUILD_MEMBER_REMOVE for real-time updates.
- Stores user list in a JSON file.
- Supports Socks5 proxy for secure connections.
- Auto-renews the user list every 20 minutes.
- Cross-platform, primarily tested on Linux.

## Installation and Setup
1. Install dependencies (on Ubuntu):
   - sudo apt-get install libwebsocketpp-dev libasio-dev libcurl4-openssl-dev
   - Install nlohmann/json using conan: conan install nlohmann_json/3.10.5
2. Clone this repository.
3. Edit config.cpp with your Discord token, guild ID, and proxy URL if needed.
4. Compile the program using make.
5. Run the executable with ./discord_collector.