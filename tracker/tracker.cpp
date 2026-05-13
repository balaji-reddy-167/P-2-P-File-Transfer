#include <bits/stdc++.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <thread>
#include <mutex>


using namespace std;


map<string , vector<string>> file_to_peers;
mutex mtx;

void handle_client(int client_socket) {
    char buffer[1024];          
                        
    while(true) {               
        memset(buffer , 0 , sizeof(buffer));
        int bytes = recv(client_socket , buffer , sizeof(buffer) , 0);
                                
        if(bytes <= 0) {        
            close(client_socket);
            return;
        }

        string request(buffer);
        cout << "Received : " << request << endl;
        
        stringstream ss(request);
        string command;
        ss >> command;

        if(command == "REGISTER") {
            string filename , port;
            ss >> filename >> port;

            string peer_ip = "127.0.0.1";
            string peer_address = peer_ip + ":" + port;

            {
                lock_guard<mutex> lock(mtx);
                file_to_peers[filename].push_back(peer_address);
            }

            string response = "Registered\n";
            send(client_socket , response.c_str(), response.size() , 0);
        }
        else if(command == "SEARCH") {
            string filename;
            ss >> filename;

            string response;

            {
                lock_guard<mutex> lock(mtx);
                if(file_to_peers.count(filename) ) {
                    for(auto &peer : file_to_peers[filename]) {
                        response += peer + " ";
                    }
                }
                else {
                    response = "not found";
                }
            }

            response += "\n";
            send(client_socket , response.c_str() , response.size() , 0);
        }
        else if(command == "LIST") {
            string response = "";
            for (auto &entry : file_to_peers) {
                string file = entry.first;
                for (auto &peer : entry.second) {
                    response += file + " " + peer + "\n";
                }
            }

            if (response.empty()) {
                response = "EMPTY";
            }

            send(client_socket, response.c_str(), response.size(), 0);
        }
        else  {
            string response = "Invalid command \n";
            send(client_socket , response.c_str() , response.size() , 0);
        }
    }
}

int main() {
    int server_socket , client_socket;
    struct sockaddr_in server_addr , client_addr;
    socklen_t addr_size ;

    server_socket = socket(AF_INET , SOCK_STREAM , 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket , (struct sockaddr*)&server_addr , sizeof(server_addr));

    listen(server_socket , 10);
    cout <<"Tracker running on port 8080 ... \n";

    while(true) {
        addr_size = sizeof(client_addr);

        client_socket = accept(server_socket , (struct sockaddr*)&client_addr , &addr_size );

        cout << "New peer connected\n";

        thread t(handle_client , client_socket);
        t.detach();
    }

    close(server_socket);
    return 0;

}