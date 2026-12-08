
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Receiver waiting...\n";

    SOCKET client = accept(s, NULL, NULL);

    int expected = 0;
    char buffer[100];

    while (true) {
        int n = recv(client, buffer, sizeof(buffer)-1, 0);
        if (n <= 0) break;

        buffer[n] = '\0';
        int seq = buffer[0] - '0';

        if (seq == expected) {
            cout << "Received Frame: " << seq << endl;
            expected = 1 - expected;
        }
        else {
            cout << "Duplicate Frame: " << seq << endl;
        }

        char ack = '0' + expected;
        cout << "Sending ACK: " << ack << endl;
        send(client, &ack, 1, 0);
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
