#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sstream>

class Server
{
private:
    int server_socket;
    std::string ip;
    int port;

public:
    Server(std::string ip, int port);
    ~Server();
    void start();
    void stop();
    void response(int client, std::string message);
    std::string receive(int client);
    int accept();
    void disconnect(int client);
};

Server::Server(std::string ip, int port) : server_socket(-1)
{
    this->ip = ip;
    this->port = port;
    this->start();
}

Server::~Server()
{
    this->stop();
}

void Server::start()
{
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    serverAddress.sin_addr.s_addr = inet_addr(ip.c_str());
    bind(server_socket, (sockaddr *)&serverAddress, sizeof(serverAddress));
    listen(server_socket, 5);
    std::cout << "Server started on port " << port << std::endl;
}

int Server::accept()
{
    sockaddr_in clientAddress;
    socklen_t clientAddrSize = sizeof(clientAddress);
    int client_socket = ::accept(server_socket, (sockaddr *)&clientAddress, &clientAddrSize);

    if (client_socket < 0)
    {
        std::cerr << "Error accepting client connection" << std::endl;
    }

    std::cout << "Connection from client " << inet_ntoa(clientAddress.sin_addr) << ":" << ntohs(clientAddress.sin_port) << " accepted" << std::endl;
    return client_socket;
}

void Server::stop()
{
    if (server_socket != -1)
    {
        close(server_socket);
        std::cout << "Server stopped" << std::endl;
    }
}

std::string Server::receive(int client)
{
    char buffer[1024];
    int bytesRead = recv(client, buffer, sizeof(buffer), 0);

    if (bytesRead < 0)
    {
        std::cerr << "Error receiving data from client" << std::endl;
        close(client);
        return NULL;
    }
    return std::string(buffer, bytesRead);
}

void Server::response(int client, std::string message)
{
    send(client, message.c_str(), message.length(), 0);
}

void Server::disconnect(int client)
{
    sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);

    getpeername(client, (sockaddr *)&addr, &addr_len);

    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &addr.sin_addr, ip, sizeof(ip));
    int port = ntohs(addr.sin_port);

    std::cout << "Client " << ip << ":" << port << " disconnected" << std::endl;
    close(client);
}

class WebServer : public Server
{

public:
    WebServer(std::string ip, int port) : Server(ip, port) {}
};

int main(int argc, char const *argv[])
{
    WebServer server = WebServer("127.0.0.1", 8080);
    std::string message = R"(HTTP/1.1 200 OK
                            Content-Type: text/html

                            <h1>Hello, World!</h1>
                            )";
    while (true)
    {
        int client = server.accept();
        std::string line;
        std::string data = server.receive(client);
        server.response(client, message);
        std::istringstream data_stream(data);
        std::getline(data_stream, line);
        std::cout << line << std::endl;
        server.disconnect(client);
    }
    return 0;
}
