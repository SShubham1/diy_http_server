#include "src/WebServer.hpp"
#include <sys/sysinfo.h>
#include <sys/utsname.h>
#include <iomanip>

void WebServer::handleApiRequest(int client, std::string method, std::string path)
{
    // /api/stats Endpoint
    if (method == "GET" && path == "/api/stats")
    {

        // Get SysInfo (Linux syscalls)
        struct sysinfo info;
        if (sysinfo(&info) != 0)
        {
            Helper::log("Error reading system info");
        }

        struct utsname osInfo;
        uname(&osInfo); // OS name (e.g. Linux)

        // Calculate Stats

        // Uptime (Hours:Minutes format)
        long uptimeSeconds = info.uptime;
        int hours = uptimeSeconds / 3600;
        int minutes = (uptimeSeconds % 3600) / 60;
        std::string uptimeStr = std::to_string(hours) + "h " + std::to_string(minutes) + "m";

        // RAM Usage
        long totalRam = info.totalram / 1024 / 1024; // in MB
        long freeRam = info.freeram / 1024 / 1024;   // in MB
        long usedRam = totalRam - freeRam;
        int ramPercent = (usedRam * 100) / totalRam;
        std::string ramStr = std::to_string(usedRam) + " / " + std::to_string(totalRam) + " MB (" + std::to_string(ramPercent) + "%)";

        // CPU Load (Simple 1 min load average)
        double cpuLoad = info.loads[0] / 65536.0;
        std::stringstream cpuStream;
        cpuStream << std::fixed << std::setprecision(2) << cpuLoad << " (Load Avg)";

        // OS Name
        std::string osName = std::string(osInfo.sysname) + " " + std::string(osInfo.release);

        // Build JSON
        std::stringstream json;
        json << "{";
        json << "\"uptime\": \"" << uptimeStr << "\",";
        json << "\"os\": \"" << osName << "\",";
        json << "\"cpu\": \"" << cpuStream.str() << "\",";
        json << "\"mem\": \"" << ramStr << "\"";
        json << "}";

        sendJSON(client, 200, json.str());
        Helper::log("API HIT: /api/stats"); // Live Data Sent
        return;
    }

    // /api/hello endpoint
    if (method == "GET" && path == "/api/hello")
    {
        std::stringstream json;
        json << "{\"hello\":\"Hello World 🌏\"}";
        sendJSON(client, 200, json.str());
        Helper::log("API HIT: /api/hello");
        return;
    }

    // 404 Logic
    std::string errorJson = "{\"error\": \"API Endpoint Not Found\"}";
    sendJSON(client, 404, errorJson);
}