
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket;
    sockaddr_in server;

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Check server IP.";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!\n";

    char ch;
    cout << "Enter an ASCII character: ";
    cin >> ch;

    int a[13] = {0};

    // Data bit positions
    int pos[] = {3, 5, 6, 7, 9, 10, 11, 12};

    unsigned char value = (unsigned char)ch;

    // Convert character into 8 bits
    for (int i = 0; i < 8; i++)
        a[pos[i]] = (value >> (7 - i)) & 1;

    // Generate even parity bits
    for (int p = 1; p <= 8; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= 12; i++) {
            if ((i & p) && i != p)
                parity ^= a[i];
        }

        a[p] = parity;
    }

    cout << "\nGenerated Hamming Code: ";
    for (int i = 1; i <= 12; i++)
        cout << a[i];

    // Introduce transmission error
    int error;
    cout << "\nEnter error position (0-12): ";
    cin >> error;

    if (error >= 1 && error <= 12)
        a[error] ^= 1;

    char code[12];

    for (int i = 1; i <= 12; i++)
        code[i - 1] = a[i] + '0';

    cout << "Sending Code: " << code << endl;

    int total = 0;
    while (total < 12) {
        int n = send(clientSocket, code + total,
                     12 - total, 0);

        if (n == SOCKET_ERROR || n == 0) {
            cout << "Sending failed!\n";
            closesocket(clientSocket);
            WSACleanup();
            return 1;
        }

        total += n;
    }

    cout << "Data sent successfully!\n";

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
