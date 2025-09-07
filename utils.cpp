#include "utils.h"
#include <fstream>
#include <iostream>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

void saveUsers(const std::vector<std::string>& usernames, const std::string& dataFile) {
    std::ofstream file(dataFile);
    if (file.is_open()) {
        json j = usernames;
        file << j.dump(4);
        std::cout << "User list saved." << std::endl;
    } else {
        std::cerr << "Unable to open file for writing." << std::endl;
    }
}

void fetchAndSaveMembers(const std::string& token, const std::string& guildId, const std::string& proxyUrl, const std::string& dataFile) {
    CURL* curl;
    CURLcode res;
    std::string readBuffer;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        std::string url = "https://discord.com/api/v10/guilds/" + guildId + "/members?limit=1000";
        struct curl_slist* headers = NULL;
        std::string auth_header = "Authorization: Bot " + token;
        headers = curl_slist_append(headers, auth_header.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        if (!proxyUrl.empty()) {
            curl_easy_setopt(curl, CURLOPT_PROXY, proxyUrl.c_str());
            curl_easy_setopt(curl, CURLOPT_PROXYTYPE, CURLPROXY_SOCKS5);
        }
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            std::cerr << "cURL error: " << curl_easy_strerror(res) << std::endl;
        } else {
            try {
                auto members = json::parse(readBuffer);
                std::vector<std::string> usernames;
                for (auto& el : members.items()) {
                    usernames.push_back(el.value()["user"]["username"]);
                }
                saveUsers(usernames, dataFile);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing JSON: " << e.what() << std::endl;
            }
        }
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}