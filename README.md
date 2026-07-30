# Multi-Threaded HTTP Server in C

This project implements a simple HTTP/1.1 web server written in pure **C** for **Linux** environments. This project demonstrates fundamental low-level system programming concepts, including POSIX Sockets, multi-threading (`pthread`), modular code organization, and basic HTTP request parsing.

---

## 🚀 Features

* **Low-Level Network I/O:** Implemented directly on top of Linux System Calls (`socket`, `bind`, `listen`, `accept`, `read`, `write`).
* **Multi-Threaded Concurrency:** Utilizes POSIX Threads (`pthread`) to handle multiple incoming client connections simultaneously without blocking the main loop.
* **HTTP/1.1 Parsing & Routing:** Parses raw HTTP GET headers to extract requested URL paths and responds with dynamic HTTP Status Codes (`200 OK` / `404 Not Found`).
* **Modular Codebase:** Cleanly separated into dedicated C modules (`server.c`, `request.c`, `response.c`, `main.c`) for maintainability.
* **Automated Build System:** Integrated with a custom `Makefile` for streamlined compilation and build management.

---

## 📁 Project Structure

-  `main.c`:  Program entry point and lifecycle control
- `server.c` : Socket initialization, event loop, and thread management
-  `request.c` : HTTP request string parsing and struct population
- `response.c` : HTTP response formatting and socket writing
- `Makefile` : Build automation script

---
## 🛠️ Prerequisites

Before building and running the project, ensure your system meets the following requirements:

* **Operating System:** Linux / POSIX-compliant environment (Ubuntu 20.04/22.04 LTS, Debian, Fedora) or **WSL2 (Windows Subsystem for Linux)**.
* **Compiler:** `gcc` (GNU Compiler Collection) supporting standard C99/C11.
* **Libraries:** POSIX Threads library (`libpthread`) — pre-installed on most Linux distributions.

## 📖 Usage

1. Clone the repository: 
2. Compile using Makefile: `make` or `make -F MakeFile`
3. Run the server: Execute `./server` and handle incoming HTTP requests on the specified port.
---
## Example:
Start the server and visit `http://localhost:8080/` to interact with it. It handles routes like `/`, `/echo/`, and `/user-agent` and responds with the appropriate content.