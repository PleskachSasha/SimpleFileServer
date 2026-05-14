# File Server & Client (C++ / Boost)

A C++17 client-server application for file operations using the Boost library.  
The server accepts connections from clients and executes file operations such as reading file contents or copying files.

---

## Features

- **File Reading**: Read contents of a file from the server. 
- **File Copying**: Copy files from one path to another.
- **Client-Server Communication**: TCP-based communication using Boost.Asio.
- **Inform Command**: List available commands.
- **Multithreading**: Each client handled in a separate thread.

---

## Requirements

- Linux or Windows
- C++17 compatible compiler
- Boost libraries (`filesystem`, `asio`, `algorithm`)
- CMake

---

##  Installation

```bash
# Clone the project
git clone https://github.com/PleskachSasha/SimpleFileServer.git
cd SimpleFileServer

# Create a build folder
mkdir build && cd build

# Run CMake
cmake ..

# Compile the project
make
```
---
## Usage

### Running the Server

```bash
./FileServer
```
The server starts on **port 8080**.

### Client Commands

The client can send the following commands to the server:

| Command | Description |
|---------|-------------|
| `inform` | Get info about available commands |
| `copy <source> <destination>` | Copy a file from source to destination |
| `read <file>` | Read the contents of a file |
| `exit` | Disconnect from the server |

### Example Session

```bash
# Request info
inform

# Copy a file
copy /home/user/file.txt /home/user/file_copy.txt

# Read a file
read /home/user/file.txt

# Disconnect
exit
```
---
## Notes

- The server currently uses blocking I/O.
- File paths must be accessible by the server process.
- Error messages are sent back to the client if operations fail.
- Multi-client support is achieved using threads.
