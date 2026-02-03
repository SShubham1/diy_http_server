#include "Server.hpp"
#include <fstream>
#include <sstream>
#include "Helper.hpp"

class WebServer : public Server
{
public:
    WebServer(std::string ip, int port) : Server(ip, port) {};

    void sendFile(int client, std::string filePath);

    void handleClient(int client) override;

    void handleApiRequest(int client, std::string method, std::string path);

    void sendJSON(int client, int statusCode, std::string body);
};