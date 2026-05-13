#include <bits/stdc++.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <thread>

using namespace std;

#define BUFFER_SIZE 1024

void handle_upload(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};

    recv(client_socket, buffer, BUFFER_SIZE, 0);

    string request(buffer);
    cout << "Upload request: " << request << endl;

    stringstream ss(request);

    string command, filename;
    ss >> command >> filename;

    if (command == "SIZE") {

        ifstream file("files/" + filename, ios::binary | ios::ate);

        if (!file) {
            string msg = "-1";
            send(client_socket, msg.c_str(), msg.size(), 0);
        } else {
            int size = file.tellg();

            string msg = to_string(size);
            send(client_socket, msg.c_str(), msg.size(), 0);
        }
    }


    else if (command == "GET") {

        int start, end;
        ss >> start >> end;

        ifstream file("files/" + filename, ios::binary);

        if (!file) {
            string msg = "FILE_NOT_FOUND";
            send(client_socket, msg.c_str(), msg.size(), 0);
        } else {

            file.seekg(start);

            int bytes_left = end - start + 1;

            while (bytes_left > 0) {

                int take = min(BUFFER_SIZE, bytes_left);

                file.read(buffer, take);

                int bytes = file.gcount();

                if (bytes <= 0) break;

                send(client_socket, buffer, bytes, 0);

                bytes_left -= bytes;
            }
        }
    }

    close(client_socket);
}

void start_upload_server(int port) {
    int server_socket, client_socket;
    sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_socket, 10);

    cout << "Upload server running on port " << port << endl;

    while (true) {
        addr_size = sizeof(client_addr);
        client_socket = accept(server_socket, (sockaddr*)&client_addr, &addr_size);

        thread t(handle_upload, client_socket);
        t.detach();
    }
}