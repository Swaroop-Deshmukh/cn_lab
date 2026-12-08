
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

struct Frame {
    int seq;
    int lost;
};

bool sendAll(SOCKET s, const char* data, int size) {
    int sent = 0;

    while (sent < size) {
        int n = send(s, data + sent, size - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }

    return true;
}

bool receiveAll(SOCKET s, char* data, int size) {
    int received = 0;

    while (received < size) {
        int n = recv(s, data + received, size - received, 0);
        if (n <= 0) return false;
        received += n;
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
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&server, sizeof(server)) != 0) {
        cout << "Connection failed!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int total, window, lostFrame;

    cout << "Enter number of frames: ";
    cin >> total;

    cout << "Enter window size: ";
    cin >> window;

    cout << "Enter frame number to simulate loss (-1 for none): ";
    cin >> lostFrame;

    if (total <= 0 || window <= 0 ||
        lostFrame < -1 || lostFrame >= total) {
        cout << "Invalid input!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    if (!sendAll(s, (char*)&total, sizeof(total))) {
        cout << "Sending failed!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int base = 0;
    bool lossInjected = false;

    while (base < total) {

        int end = base + window;

        if (end > total)
            end = total;

        cout << "\nSending Window: " << base
             << " to " << end - 1 << endl;

        // Send all frames in the window
        for (int i = base; i < end; i++) {

            Frame f;
            f.seq = i;

            f.lost = (i == lostFrame && !lossInjected);

            if (f.lost)
                lossInjected = true;

            cout << "Sending Frame: " << i;

            if (f.lost)
                cout << " (Simulated Loss)";

            cout << endl;

            if (!sendAll(s, (char*)&f, sizeof(f))) {
                cout << "Send failed!\n";
                closesocket(s);
                WSACleanup();
                return 1;
            }
        }

        int oldBase = base;

        // Receive acknowledgements
        for (int i = base; i < end; i++) {

            int ack;

            if (!receiveAll(s, (char*)&ack, sizeof(ack))) {
                cout << "ACK reception failed!\n";
                closesocket(s);
                WSACleanup();
                return 1;
            }

            cout << "Received Cumulative ACK: "
                 << ack << endl;

            if (ack > base && ack <= end)
                base = ack;
        }

        if (base == oldBase) {
            cout << "\nNo progress! Retransmitting window...\n";
        }
    }

    cout << "\nAll frames transmitted successfully!\n";

    closesocket(s);
    WSACleanup();

    return 0;
}
