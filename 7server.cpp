
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

struct Frame {
    int seq;
    int lost;
};

struct ACK {
    int seq;
    int received;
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

    bool received[1000] = {false};
    int delivered = 0;

    while (delivered < total) {
        Frame f;

        if (!receiveAll(client, (char*)&f, sizeof(f)))
            break;

        cout << "\nReceived Frame: " << f.seq << endl;

        ACK ack;
        ack.seq = f.seq;
        ack.received = 0;

        if (f.lost) {
            cout << "Frame " << f.seq << " Lost!\n";
            cout << "No ACK sent for Frame " << f.seq << endl;
        }
        else if (f.seq >= 0 && f.seq < total) {
            received[f.seq] = true;
            ack.received = 1;

            cout << "Frame Accepted and Buffered\n";
            cout << "Sending ACK: " << f.seq << endl;
        }

        if (!sendAll(client, (char*)&ack, sizeof(ack)))
            break;

        while (delivered < total && received[delivered]) {
            cout << "Delivering Frame: " << delivered << endl;
            delivered++;
        }
    }

    if (delivered == total)
        cout << "\nAll frames received successfully!\n";
    else
        cout << "\nTransmission incomplete!\n";

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
