#include <string>
#include <mutex>
#include <iostream>

// Global Mutex for safe logging
std::mutex logMutex;

namespace Helper
{
    std::string getMimeType(std::string filePath)
    {
        if (filePath.find(".html") != std::string::npos) return "text/html";
        if (filePath.find(".css") != std::string::npos) return "text/css";
        if (filePath.find(".js") != std::string::npos) return "application/javascript";
        if (filePath.find(".png") != std::string::npos) return "image/png";
        if (filePath.find(".jpg") != std::string::npos) return "image/jpeg";
        if (filePath.find(".ico") != std::string::npos) return "image/x-icon";
        return "text/plain";
    }

    // Helper function to print logs safely
    void log(std::string message) {
        std::lock_guard<std::mutex> lock(logMutex);
        std::cout << message << std::endl;
    }
}