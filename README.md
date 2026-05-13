# P2P File Transfer System

## Overview

This project is a Peer-to-Peer (P2P) File Transfer System developed using C++, TCP sockets, multithreading, Node.js, and React.

The system allows peers to:

* Register files with a tracker
* Search files available in the network
* Download files directly from other peers
* Upload files concurrently using multithreading
* View registered files through a frontend interface

The tracker only maintains metadata about files and peers, while the actual file transfer happens directly between peers.

---

# Technologies Used

## Backend and Networking

* C++
* TCP Socket Programming
* Multithreading
* Node.js
* Express.js

## Frontend

* React.js
* Vite

---

# Project Structure

```text
p2p-file-transfer/
│
├── tracker/
│   └── tracker.cpp
│
├── peer1/
│   ├── peer.cpp
│   ├── upload.cpp
│   ├── download.cpp
│   └── files/
│
├── peer2/
│   ├── peer.cpp
│   ├── upload.cpp
│   ├── download.cpp
│   └── files/
│
├── backend/
│   ├── server.js
│   └── package.json
│
├── frontend/
│   ├── src/
│   └── package.json
│
└── README.md
```

---

# System Architecture

```text
Frontend (React)
        ↓
Backend (Node.js)
        ↓
Tracker (C++)
        ↓
Peer Discovery
        ↓
Peer-to-Peer File Transfer
```

---

# Components Explanation

## 1. Tracker

The tracker acts as the central coordinator of the P2P network.

### Responsibilities

* Maintains metadata of files and peers
* Handles REGISTER requests
* Handles SEARCH requests
* Handles LIST requests
* Returns peer information to requesting peers

### Data Structure Used

```cpp
map<string, vector<string>> file_map;
```

### Supported Commands

#### REGISTER

Registers a file with a peer.

Example:

```text
REGISTER file1.txt 127.0.0.1:5001
```

---

#### SEARCH

Searches for peers containing a file.

Example:

```text
SEARCH file1.txt
```

---

#### LIST

Returns all registered files and corresponding peers.

Example:

```text
LIST
```

---

# 2. Peer

Each peer acts as both:

* Client
* Server

### Features

* Registers files with tracker
* Searches files
* Downloads files
* Uploads files
* Supports multithreading

---

# 3. Upload Server

The upload server:

* Accepts incoming peer requests
* Reads requested file chunks
* Sends chunks using TCP sockets

### Main Function

```cpp
handle_upload()
```

### Features

* Chunk-based transfer
* Binary file transfer
* Concurrent uploads using threads

---

# 4. Download Module

The download module:

* Connects to another peer
* Requests file chunks
* Receives data using recv()
* Reconstructs file locally

### Main Function

```cpp
download_file()
```

### Features

* Chunk-based downloading
* Dynamic peer connection
* Binary-safe transfer

---

# 5. Backend

The backend is developed using Node.js and Express.js.

### Responsibilities

* Connects frontend with tracker and peers
* Handles API requests
* Manages communication flow

### APIs

* /register
* /search
* /download
* /list

---

# 6. Frontend

The frontend is developed using React.js and Vite.

### Features

* Dashboard interface
* Register file
* Search and download files
* View registered files table

---

# Multithreading

The upload server runs in a separate thread.

```cpp
thread upload_thread(start_upload_server, my_port);
upload_thread.detach();
```

### Advantages

* Simultaneous uploads and downloads
* Better responsiveness
* Concurrent peer communication

---

# Chunk-Based File Transfer

Files are transferred in smaller chunks instead of sending the entire file at once.

### Advantages

* Efficient memory usage
* Better scalability
* Supports large files
* Easier recovery from failures

---

# How to Run the Project

## Step 1: Compile Tracker

```bash
g++ tracker.cpp -o tracker
./tracker
```

---

## Step 2: Compile Peer

```bash
g++ peer.cpp -o peer -pthread
./peer
```

Run separate peers in different terminals.

---

## Step 3: Start Backend

```bash
node server.js
```

---

## Step 4: Start Frontend

```bash
npm install
npm run dev
```

---

# Working Flow

1. Peer starts upload server.
2. Peer registers files with tracker.
3. Another peer searches file.
4. Tracker returns peer address.
5. Download peer connects directly.
6. File is transferred chunk-by-chunk.
7. File is reconstructed locally.

---

# Features

* Peer-to-Peer file transfer
* TCP socket communication
* Chunk-based transfer
* Multithreading support
* React frontend
* Node.js backend
* Real-time file registration
* Dynamic peer discovery

---

# Future Improvements

* Parallel chunk downloading
* File progress bar
* Authentication system
* Encryption support
* Multiple tracker support
* File integrity verification

---

# Conclusion

This project demonstrates the implementation of a complete Peer-to-Peer file sharing system using TCP sockets and multithreading. The project integrates low-level networking concepts with modern frontend and backend technologies to create a real-time distributed file transfer application.


