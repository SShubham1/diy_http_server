#include <string>
class Server
{
protected:
    int server_socket;
    std::string ip;
    int port;

public:
    Server(std::string ip, int port);
    virtual ~Server();

    void start();
    void stop();
    
    std::string receive(int client);
    void sendData(int client, std::string message);
    void disconnect(int client);

    std::string getClientAddress(int client);
    int getClientPort(int client);

    virtual void handleClient(int client) = 0; 
};