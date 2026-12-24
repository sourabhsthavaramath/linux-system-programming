
# Linux System Programming

![C](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Linux](https://img.shields.io/badge/Platform-Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![POSIX](https://img.shields.io/badge/POSIX-System_Calls-0078D4?style=for-the-badge)
![GCC](https://img.shields.io/badge/Compiler-GCC-A42E2B?style=for-the-badge)
![Make](https://img.shields.io/badge/Build-Make-6DA55F?style=for-the-badge)

## Overview

A collection of Linux system programming applications written in C, demonstrating low-level file operations, TCP/IP socket communication, POSIX multithreading, memory mapping, and device interaction.

The repository focuses on understanding Linux system interfaces through practical implementations of command-line utilities, client-server communication, and framebuffer programming.

## Key Features

- Implementation of common Linux command-line utilities.
- Low-level file handling using POSIX system calls.
- TCP client-server communication using sockets.
- Multithreading using POSIX threads.
- Direct framebuffer access through Linux device files.
- BMP image display using memory-mapped framebuffer memory.
- Automated compilation using Makefile.

## Repository Structure

```text
linux-system-programming/
├── file_operations/
│   ├── my_cat.c
│   ├── my_cp.c
│   ├── my_head.c
│   ├── my_tail.c
│   └── wc.c
├── networking/
│   ├── client.c
│   └── server.c
├── advanced/
│   └── bmp_display.c
├── Makefile
├── .gitignore
└── README.md
```

## Implemented Programs

### 1. File Operations

| Program | Description |
|---------|-------------|
| [my_cat.c](file_operations/my_cat.c) | Displays file contents |
| [my_cp.c](file_operations/my_cp.c) | Copies file contents |
| [my_head.c](file_operations/my_head.c) | Displays the beginning of a file |
| [my_tail.c](file_operations/my_tail.c) | Displays the end of a file |
| [wc.c](file_operations/wc.c) | Performs file content counting |

These programs demonstrate educational implementations of common Linux utilities using low-level file operations.

### 2. Network Programming

| Program | Description |
|---------|-------------|
| [client.c](networking/client.c) | TCP client communication |
| [server.c](networking/server.c) | TCP server communication |

```mermaid
flowchart LR
    A[TCP Client] <-->|Socket Communication| B[TCP Server]
    B --> C[Request Handling]
```

### 3. Framebuffer Programming

| Program | Description |
|---------|-------------|
| [bmp_display.c](advanced/bmp_display.c) | Displays a 32-bit BMP image using Linux framebuffer memory |

```mermaid
flowchart TD
    A[BMP Image File] --> B[Read BMP Header]
    B --> C[Validate Image Format]
    C --> D[Read Pixel Data]
    D --> E[Memory-Mapped Framebuffer]
    E --> F[Display Image]
```

The framebuffer application accesses `/dev/fb0`, retrieves display information using `ioctl()`, and maps framebuffer memory using `mmap()`.

## System Calls and APIs

| Category | System Calls / APIs |
|----------|---------------------|
| File Operations | `open()`, `read()`, `write()`, `close()`, `lseek()` |
| Networking | `socket()`, `bind()`, `listen()`, `accept()`, `connect()` |
| Multithreading | POSIX pthread APIs |
| Memory Mapping | `mmap()`, `munmap()` |
| Device Control | `ioctl()` |

## Development Environment

- Programming Language: C
- Operating System: Linux
- Compiler: GCC
- Build Tool: GNU Make
- Interfaces: POSIX and Linux system APIs
- Version Control: Git

## Build Instructions

### Clone the Repository

```bash
git clone https://github.com/sourabhsthavaramath/linux-system-programming.git
cd linux-system-programming
```

### Compile the Programs

```bash
make
```

Compiled executables are generated in the `bin/` directory.

### Clean Compiled Binaries

```bash
make clean
```

## Usage

### File Operations

```bash
./bin/my_cat file.txt
./bin/my_cp source.txt destination.txt
./bin/my_head file.txt
./bin/my_tail file.txt
./bin/wc file.txt
```

### TCP Client-Server Communication

Start the server in one terminal:

```bash
./bin/server
```

Run the client in another terminal:

```bash
./bin/client
```

Ensure the client and server network configuration matches before running.

### Framebuffer Image Display

```bash
./bin/bmp_display image.bmp
```

Requirements:

- Linux system with framebuffer support.
- Access to `/dev/fb0`.
- A compatible 32-bit BMP image.
- Image dimensions within the display resolution.

## Concepts Demonstrated

- Linux system programming
- POSIX system calls
- File descriptors
- Low-level file I/O
- Socket programming
- TCP/IP communication
- POSIX multithreading
- Memory-mapped device access
- Linux device files
- Error handling
- Automated compilation

## Project Scope

This repository contains educational implementations of Linux system programming concepts. The applications are intended to demonstrate fundamental system interfaces rather than provide complete replacements for standard GNU/Linux utilities.

## Author

**Sourabh B Sthavaramath**

[GitHub Profile](https://github.com/sourabhsthavaramath)
