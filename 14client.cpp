
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int choice;
    cout << "1. TCP Client\n";
    cout << "2. UDP Client\n";
    cout << "Enter choice: ";
    cin >> choice;

    string ip, message;

    cout << "Enter server IP: ";
    cin >> ip;

    cin.ignore();

    cout << "Enter message: ";
    getline(cin, message);

    SOCKET s = socket(AF_INET,
        choice == 1 ? SOCK_STREAM : SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(choice == 1 ? 8085 : 8086);
    server.sin_addr.s_addr = inet_addr(ip.c_str());

    if (choice == 1) {
        if (connect(s, (sockaddr*)&server,
                    sizeof(server)) == SOCKET_ERROR) {
            cout << "Connection failed!\n";
        }
        else {
            send(s, message.c_str(),
                 (int)message.size(), 0);

            shutdown(s, SD_SEND);
            cout << "TCP message sent!\n";
        }
    }
    else if (choice == 2) {
        sendto(s, message.c_str(),
               (int)message.size(), 0,
               (sockaddr*)&server, sizeof(server));

        cout << "UDP message sent!\n";
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
