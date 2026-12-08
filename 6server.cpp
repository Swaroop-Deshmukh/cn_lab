
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

struct Frame {
    int seq;
    int lost;
};

bool receiveAll(SOCKET s, char* data, int size) {
    int received = 0;

    while (received < size) {
        int n = recv(s, data + received, size - received, 0);
        if (n <= 0) return false;
        received += n;
    }

    return true;
}

bool sendAll(SOCKET s, const char* data, int size) {
    int sent = 0;

    while (sent < size) {
        int n = send(s, data + sent, size - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Receiver waiting for sender...\n";

    SOCKET client = accept(s, NULL, NULL);

    int total;

    if (!receiveAll(client, (char*)&total, sizeof(total))) {
        closesocket(client);
        closesocket(s);
        WSACleanup();
        return 0;
    }

    int expected = 0;
    Frame frame;

    while (expected < total) {

        if (!receiveAll(client, (char*)&frame, sizeof(frame)))
            break;

        cout << "\nReceived Frame: " << frame.seq << endl;

        if (frame.lost) {
            cout << "Frame " << frame.seq << " Lost!\n";
        }
        else if (frame.seq == expected) {
            cout << "Frame Accepted\n";
            expected++;
        }
        else {
            cout << "Out of Order! Frame Discarded\n";
        }

        int ack = expected;

        cout << "Sending Cumulative ACK: " << ack << endl;

        if (!sendAll(client, (char*)&ack, sizeof(ack)))
            break;
    }

    cout << "\nAll frames received successfully!\n";

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
