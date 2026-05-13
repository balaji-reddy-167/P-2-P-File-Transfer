#include <bits/stdc++.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

#define BUFFER_SIZE 1024
#define CHUNK_SIZE 1000

int connect_peer(string ip , int port ) {
    int sock = socket(AF_INET , SOCK_STREAM , 0);

    sockaddr_in peer_addr;
    peer_addr.sin_family = AF_INET;
    peer_addr.sin_port = htons(port);

    inet_pton(AF_INET, ip.c_str(), &peer_addr.sin_addr);

    if (connect(sock, (sockaddr*)&peer_addr, sizeof(peer_addr)) < 0)
        return -1;

    return sock; 
}

void download_file(string peer_address , string filename) {
    string ip;
    int port;

    int pos = peer_address.find(':');

    ip = peer_address.substr(0 , pos);
    port = stoi(peer_address.substr(pos+1));

    int sock = connect_peer(ip , port);
    string req = "SIZE " + filename;
    send(sock , req.c_str() , req.size() , 0);

    char buffer[BUFFER_SIZE] = {0};
    recv(sock , buffer , BUFFER_SIZE , 0);

    string s(buffer);

    if (s.empty() || !isdigit(s[0]) && s[0] != '-') {
        cout << "Invalid SIZE response: " << s << endl;
        close(sock);
        return;
    }

    int file_size = stoi(s);

    close(sock);

    if(file_size == -1) {
        cout << "File is not found on peer\n";
        return ;
    }

    cout << "File size: " << file_size << endl;

    ofstream file("files/" + filename , ios::binary);

    for(int start = 0; start < file_size;start+= CHUNK_SIZE) {
        int end = min(start + CHUNK_SIZE-1, file_size-1);

        sock = connect_peer(ip , port);

        string request = "GET " + filename + " " + to_string(start) + " " + to_string(end);
        
        send(sock , request.c_str() , request.size() , 0);

        while(true) {
            int bytes = recv(sock , buffer , BUFFER_SIZE , 0);

            if(bytes <= 0) break;

            file.write(buffer , bytes);
        }

        close(sock);
        cout << "Chunk downloaded: "
             << start << " - " << end << endl;
    }

    file.close();

    cout <<"Download Completed: " << filename << endl;
}