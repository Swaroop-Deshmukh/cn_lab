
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
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    int seq = 0;
    int frames;

    cout << "Enter number of frames: ";
    cin >> frames;

    for (int i = 0; i < frames; i++) {
        char frame = '0' + seq;

        cout << "\nSending Frame: " << seq << endl;
        send(s, &frame, 1, 0);

        char ack;
        int n = recv(s, &ack, 1, 0);

        if (n <= 0) break;

        cout << "Received ACK: " << ack << endl;

        if (ack - '0' == 1 - seq) {
            cout << "Frame transmitted successfully!\n";
            seq = 1 - seq;
        }
        else {
            cout << "Incorrect ACK. Retransmitting...\n";
            i--;
        }
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
