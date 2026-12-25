# Linux System Programming

![C](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Linux](https://img.shields.io/badge/Platform-Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![GCC](https://img.shields.io/badge/Compiler-GCC-blue?style=for-the-badge)
![POSIX](https://img.shields.io/badge/Standard-POSIX-orange?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)

## Overview

This repository contains Linux system programming implementations
written in C, focusing on direct interaction with the Linux operating
system through system calls and POSIX APIs.

The project demonstrates fundamental concepts such as file handling,
TCP socket communication, multithreading, memory mapping, and
framebuffer programming.

It serves as a practical collection of low-level programming
implementations relevant to Linux and embedded systems development.

## Key Features

- Implementation of common Linux file utilities
- Low-level file handling using system calls
- TCP client-server communication
- Multithreading using POSIX threads
- Memory mapping using mmap
- Linux framebuffer programming
- Automated compilation using Makefile

## Repository Structure

```text
linux-system-programming/
│
├── file_operations/
│   ├── my_cat.c
│   ├── my_cp.c
│   ├── my_head.c
│   ├── my_tail.c
│   └── wc.c
│
├── networking/
│   ├── client.c
│   └── server.c
│
├── advanced/
│   └── bmp_display.c
│
├── .gitignore
├── Makefile
├── LICENSE
└── README.md
```

## Program Description

### 1. File Operations

Implementations of common Linux command-line utilities
using low-level file operations.

| File | Description |
|------|-------------|
| `my_cat.c` | Displays the contents of a file |
| `my_cp.c` | Copies data from one file to another |
| `my_head.c` | Displays the initial lines of a file |
| `my_tail.c` | Displays the final lines of a file |
| `wc.c` | Counts lines, words, and bytes in a file |

### 2. Networking

TCP socket-based client-server communication using POSIX threads.

| File | Description |
|------|-------------|
| `server.c` | TCP server for handling client communication |
| `client.c` | TCP client for establishing server communication |

The networking programs demonstrate:

- Socket creation
- Connection establishment
- TCP data transmission and reception
- Multithreaded communication

### 3. Advanced System Programming

| File | Description |
|------|-------------|
| `bmp_display.c` | Displays a compatible BMP image using the Linux framebuffer |

The framebuffer implementation demonstrates:

- Device file access
- Memory mapping
- Framebuffer interaction
- BMP image processing

## System Architecture

```mermaid
flowchart TD
    A[C Application] --> B[POSIX APIs and System Calls]
    B --> C[Linux Kernel]
    C --> D[File System]
    C --> E[Network Stack]
    C --> F[Device Drivers]
    F --> G[Framebuffer Device]
```

## Technologies Used

| Technology | Purpose |
|------------|---------|
| C | Low-level system programming |
| Linux | Operating system environment |
| POSIX APIs | Operating system interaction |
| GCC | Source code compilation |
| TCP/IP | Network communication |
| POSIX Threads | Multithreaded execution |
| Memory Mapping | Framebuffer memory access |
| GNU Make | Build automation |
| Git | Version control |

## Prerequisites

- Linux operating system
- GCC compiler
- GNU Make
- Git

On Ubuntu or Debian-based distributions:

```bash
sudo apt update
sudo apt install build-essential git
```

## Getting Started

### Clone the Repository

```bash
git clone https://github.com/sourabhsthavaramath/linux-system-programming.git
cd linux-system-programming
```

### Compile All Programs

```bash
make
```

All generated executable files are stored in the `bin/` directory.

### Clean Build Files

```bash
make clean
```

### Rebuild All Programs

```bash
make clean
make
```

## Usage

### File Operations

Display file contents:

```bash
./bin/my_cat sample.txt
```

Copy a file:

```bash
./bin/my_cp source.txt destination.txt
```

Display initial lines:

```bash
./bin/my_head sample.txt
```

Display final lines:

```bash
./bin/my_tail sample.txt
```

Display file statistics:

```bash
./bin/wc sample.txt
```

Replace the example filenames with actual files available
on your system.

### TCP Client-Server Communication

Open two separate terminal windows.

Terminal 1 - Start the server:

```bash
./bin/server
```

Terminal 2 - Start the client:

```bash
./bin/client
```

Default network configuration:

| Parameter | Value |
|-----------|-------|
| Protocol | TCP |
| IP Address | 127.0.0.1 |
| Port | 9734 |

```mermaid
flowchart LR
    A[TCP Client] <-->|TCP Socket Communication| B[TCP Server]
```

Use `Ctrl+C` to terminate the programs.

### Framebuffer Programming

The BMP display program requires a Linux system with an
accessible framebuffer device.

Requirements:

- Accessible `/dev/fb0` device
- Compatible framebuffer pixel format
- Compatible 32-bit BMP image

The framebuffer example may not work in environments
where framebuffer hardware is unavailable, including
some virtual machines and WSL configurations.

## System Programming Concepts Demonstrated

- File descriptors
- File input/output
- System calls
- TCP socket programming
- Client-server architecture
- POSIX threads
- Inter-thread communication
- Memory mapping
- Linux device files
- Framebuffer programming
- Build automation

## Learning Objectives

- Understand interaction between user-space applications
  and the Linux kernel.
- Gain practical experience with Linux system calls.
- Understand low-level file operations.
- Develop socket-based networking applications.
- Explore multithreaded programming using POSIX threads.
- Understand memory mapping and device-level access.
- Practice modular repository organization and build automation.

## License

This project is licensed under the MIT License.

See the [LICENSE](LICENSE) file for details.

## Author

**Sourabh B. Sthavaramath**

Embedded Systems | Embedded C | Embedded Linux | System Programming

GitHub: [sourabhsthavaramath](https://github.com/sourabhsthavaramath)
