#include "Server.hpp"
#include <netinet/in.h>
#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
#include <thread>
#include "Helper.hpp"

Server::Server(std::string ip, int port) : server_socket(-1), ip(ip), port(port) {}

Server::~Server() { this->stop(); }

std::string Server::getClientAddress(int client)
{
    sockaddr_in clientAddress;
    socklen_t clientAddrSize = sizeof(clientAddress);

    if (getpeername(client,
                    (sockaddr *)&clientAddress,
                    &clientAddrSize) == -1)
    {
        return "";
    }

    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET,
              &clientAddress.sin_addr,
              clientIP,
              INET_ADDRSTRLEN);

    return std::string(clientIP);
}

int Server::getClientPort(int client)
{
    sockaddr_in clientAddress;
    socklen_t clientAddrSize = sizeof(clientAddress);

    if (getpeername(client,
                    (sockaddr *)&clientAddress,
                    &clientAddrSize) == -1)
    {
        return -1;
    }
    // Convert Port to host byte order
    return ntohs(clientAddress.sin_port);
}

void Server::start()
{
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0)
        exit(1);

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    serverAddress.sin_addr.s_addr = inet_addr(ip.c_str());

    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if (bind(server_socket, (sockaddr *)&serverAddress, sizeof(serverAddress)) < 0)
    {
        std::cerr << "Bind Failed" << std::endl;
        exit(1);
    }

    if (listen(server_socket, 5) < 0)
        exit(1);

    Helper::log("Server started on " + ip + ":" + std::to_string(port));

    while (true)
    {
        sockaddr_in clientAddress;
        socklen_t clientAddrSize = sizeof(clientAddress);
        int client = accept(server_socket, (sockaddr *)&clientAddress, &clientAddrSize);

        if (client < 0)
            continue;

        char clientIP[INET_ADDRSTRLEN];
        // Convert IP binary to string
        inet_ntop(AF_INET, &(clientAddress.sin_addr), clientIP, INET_ADDRSTRLEN);
        // Convert Port to host byte order
        unsigned short clientPort = ntohs(clientAddress.sin_port);

        Helper::log("Client " + (std::string)clientIP + ":" + std::to_string(clientPort) + " Connected");
        std::thread t(&Server::handleClient, this, client);
        t.detach();
    }
}

void Server::stop()
{
    if (server_socket != -1)
        close(server_socket);
}

std::string Server::receive(int client)
{
    char buffer[1024] = {0};
    int bytesRead = recv(client, buffer, sizeof(buffer), 0);
    if (bytesRead <= 0)
        return "";
    return std::string(buffer, bytesRead);
}

void Server::sendData(int client, std::string message)
{
    send(client, message.c_str(), message.length(), 0);
}

void Server::disconnect(int client)
{
    Helper::log("Client " + getClientAddress(client) + ":" + std::to_string(getClientPort(client)) + " Disconnected");
    close(client);
}