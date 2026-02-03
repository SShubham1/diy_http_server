#include "WebServer.hpp"

int main()
{
    WebServer server("127.0.0.1", 8080);
    server.start();
    return 0;
}