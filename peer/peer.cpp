#include <bits/stdc++.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <thread>

using namespace std;

#define TRACKER_PORT 8080
#define TRACKER_IP "127.0.0.1"

void start_upload_server(int port);
void download_file(string peer_address, string filename);

int connect_to_tracker() {
    int sock = socket(AF_INET , SOCK_STREAM , 0);

    sockaddr_in tracker_addr;
    tracker_addr.sin_family = AF_INET;
    tracker_addr.sin_port = htons(TRACKER_PORT);
    inet_pton(AF_INET , TRACKER_IP ,&tracker_addr.sin_addr);

    if(connect(sock , (sockaddr*)&tracker_addr , sizeof(tracker_addr)) < 0) {
        cout << "Tracker connection failed\n";
        exit(1);
    }

    return sock;
}

string send_to_tracker(string request) {
    int sock = connect_to_tracker();

    send(sock , request.c_str() , request.size() , 0);

    char buffer[1024] = {0};

    recv(sock , buffer , sizeof(buffer) , 0);

    close(sock);
    return string(buffer);
}

int main() {
    int my_port;
    cout << "Enter your peer port: ";
    cin >> my_port;

    thread upload_thread(start_upload_server, my_port);
    upload_thread.detach();
    while(true) {
        cout << "\n 1.Register File \n 2. Search File \n 3.Exit \n Choice:";
        int c;
        cin>>c;

        if(c  == 1) {
            string f;
            cout << "Enter file name: ";
            cin >> f;

            string r = "REGISTER " + f + " " + to_string(my_port);
            string res = send_to_tracker(r);
            
            cout << "Tracker : " << res << endl;
        }
        else if(c == 2) {
            string f;
            cout << "Enter file name: ";
            cin >> f;

            string r = "SEARCH " + f ;
            string res = send_to_tracker(r);
            
            cout << "Peers with file : " << res << endl;

            if (res != "NOT_FOUND\n") {
                stringstream ss(res);
                string peer;

                ss >> peer;  // take first peer

                cout << "Downloading from: " << peer << endl;

                download_file(peer, f);
            }
        }
        else {
            break;
        }

    }

    return 0;
}