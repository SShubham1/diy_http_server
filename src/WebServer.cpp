#include <fstream>
#include <sstream>
#include "Helper.hpp"
#include "WebServer.hpp"

void WebServer::sendJSON(int client, int statusCode, std::string body) {
    std::stringstream headers;
    headers << "HTTP/1.1 " << statusCode << " OK\r\n";
    headers << "Content-Type: application/json\r\n";
    headers << "Content-Length: " << body.length() << "\r\n";
    headers << "Connection: close\r\n\r\n";

    sendData(client, headers.str());
    sendData(client, body);
}

void WebServer::sendFile(int client, std::string filePath)
{
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open())
    {
        std::string notFound = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
        sendData(client, notFound);

        Helper::log("404 Not Found: " + filePath);
        return;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string body = buffer.str();
    std::string mimeType = Helper::getMimeType(filePath);

    std::stringstream headers;
    headers << "HTTP/1.1 200 OK\r\n";
    headers << "Content-Type: " << mimeType << "\r\n";
    headers << "Content-Length: " << body.length() << "\r\n";
    headers << "Connection: close\r\n\r\n";

    sendData(client, headers.str());
    sendData(client, body);
    file.close();
}

void WebServer::handleClient(int client)
{
    std::string data = receive(client);
    if (data.empty())
    {
        disconnect(client);
        return;
    }

    std::istringstream stream(data);
    std::string method, path, version;
    stream >> method;

    if (method == "GET")
    {
        stream >> path;
        if (path == "/")
            path = "/index.html";

        std::stringstream logMsg;
        stream >> version;
        logMsg << method << " " << path << " " << version;
        Helper::log(logMsg.str());

        if (path.find("..") != std::string::npos)
        {
            Helper::log("HACK BLOCKED: " + path);
            std::string forbidden = "HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\n\r\n";
            sendData(client, forbidden);
            disconnect(client);
            return;
        }
        if (path.rfind("/api/", 0) == 0)
        {
            handleApiRequest(client, method, path);
        }
        else
        {
            Helper::log("Serving public" + path);
            sendFile(client, "public" + path);
        }
    }
    disconnect(client);
}