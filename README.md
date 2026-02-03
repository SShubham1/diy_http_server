# C++ HTTP Web Server (From Scratch) 🚀

A lightweight, multi-threaded HTTP server built entirely from scratch using **C++** and **Berkeley Sockets (POSIX)**. This project aims to demystify web servers by implementing core networking concepts without relying on high-level frameworks like Express or Flask.

It serves static files, handles concurrent client connections, and exposes a **REST API** that interacts directly with the **Linux Kernel** to fetch real-time system statistics.

### ⚡ Key Features

* **Core Networking:** Implemented raw TCP communication using `socket()`, `bind()`, `listen()`, and `accept()`.
* **Concurrency:** Handles multiple clients simultaneously using `std::thread` and connection detaching.
* **Thread Safety:** Implemented `std::mutex` for safe logging and resource management across threads.
* **System Internals:** Uses Linux syscalls (`sysinfo`, `uname`) to monitor real-time **CPU, RAM, and Uptime**.
* **Hybrid Architecture:** Acts as both a **Static File Server** and an **API Server**.
* **Interactive Dashboard:** Includes a custom Cyberpunk-themed Frontend (HTML/JS) to visualize server health.

### 🛠️ Tech Stack

* **Language:** C++ (Standard Library)
* **Networking:** Berkeley Sockets API ( `<netinet/in.h>`, `<sys/socket.h>` )
* **OS APIs:** Linux System Calls ( `<sys/sysinfo.h>` )
* **Frontend:** HTML5, CSS3, Vanilla JavaScript