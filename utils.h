#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <string>

void saveUsers(const std::vector<std::string>& usernames, const std::string& dataFile);
void fetchAndSaveMembers(const std::string& token, const std::string& guildId, const std::string& proxyUrl, const std::string& dataFile);

#endif // UTILS_H