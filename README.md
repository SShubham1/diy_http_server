# DIY C++ HTTP Web Server (From Scratch) 🚀

A lightweight, multi-threaded HTTP server built entirely from scratch using **C++** and **Berkeley Sockets (POSIX)**. This project aims to demystify web servers by implementing core networking concepts without relying on high-level frameworks like Express or Flask.

It serves static files, handles concurrent client connections, and exposes a **REST API** that interacts directly with the **Linux Kernel** to fetch real-time system statistics.

![Project Status](https://img.shields.io/badge/status-active-brightgreen)
![Platform](https://img.shields.io/badge/platform-Linux-blue)
![License](https://img.shields.io/badge/license-MIT-orange)

## ⚡ Key Features

- **Core Networking:** Implemented raw TCP communication using `socket()`, `bind()`, `listen()`, and `accept()`.
- **Concurrency:** Handles multiple clients simultaneously using `std::thread` and connection detaching.
- **Thread Safety:** Implemented `std::mutex` for safe logging and resource management across threads.
- **System Internals:** Uses Linux syscalls (`sysinfo`, `uname`) to monitor real-time **CPU, RAM, and Uptime**.
- **Hybrid Architecture:** Acts as both a **Static File Server** and an **API Server**.
- **Interactive Dashboard:** Includes a custom Cyberpunk-themed Frontend (HTML/JS) to visualize server health.

## 💻 Supported Systems

This project uses Linux-specific system calls (`<sys/sysinfo.h>`, `<sys/utsname.h>`) for monitoring features.

- **Supported OS:** Linux (Fedora, Ubuntu, Debian, Arch, etc.) and WSL2.
- **Not Supported:** Windows (Native), macOS (requires modification to system calls).

## 🛠️ Tech Stack

- **Language:** C++17 (Standard Library)
- **Networking:** Berkeley Sockets API
- **Frontend:** HTML5, CSS3 (Grid/Flexbox), Vanilla JavaScript

## 🚀 Getting Started

### Prerequisites

You need a C++ compiler and a Linux Distro installed.

### Procedure to Run

1. **Clone the repository**

```bash
git clone https://github.com/SShubham1/diy_http_server
cd diy_http_server
```

2. **Compile the source code**
   You need to link the `pthread` library for multi-threading.

```bash
g++ -o server src/main.cpp src/Server.cpp src/WebServer.cpp src/Helper.cpp routes.cpp -pthread
```

3. **Run the Server**

```bash
./server
```

4. **Access the Dashboard**
   Open your browser and navigate to:
   `http://127.0.0.1:8080`

## 📂 Project Structure

```
├── public/             # Static files (HTML, CSS, JS)
│   ├──  index.html     # Dashboard UI
|   └──  favicon.ico    # Favicon
├── src/                # Core Server Logic
│   ├── main.cpp        # Entry point
│   ├── Server.cpp      # Socket & Networking Logic
│   ├── WebServer.cpp   # HTTP Protocol Handling
│   └── Helper.cpp      # Utilities (Logging, MIME types)
├── routes.cpp          # API Route Definitions
└── README.md
```

## 🔌 API Endpoints

| Method | Endpoint     | Description                                     |
| ------ | ------------ | ----------------------------------------------- |
| `GET`  | `/`          | Serves the System Dashboard (`index.html`)      |
| `GET`  | `/api/stats` | Returns JSON with CPU, RAM, OS, and Uptime info |
| `GET`  | `/api/hello` | Returns a test JSON response                    |

## 🛡️ License

This project is licensed under the MIT License - see the [LICENSE](https://www.google.com/search?q=LICENSE) file for details.
