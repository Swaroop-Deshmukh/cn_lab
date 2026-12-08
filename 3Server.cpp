
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket, clientSocket;
    sockaddr_in server, client;
    int clientSize = sizeof(client);

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));
    listen(serverSocket, 1);

    cout << "Server waiting for client...\n";

    clientSocket = accept(serverSocket,
        (sockaddr*)&client, &clientSize);

    cout << "Client connected!\n";

    char code[12];
    int total = 0;

    while (total < 12) {
        int n = recv(clientSocket, code + total, 12 - total, 0);
        if (n <= 0) {
            cout << "Connection failed.\n";
            closesocket(clientSocket);
            closesocket(serverSocket);
            WSACleanup();
            return 1;
        }
        total += n;
    }

    int a[13] = {0};

    for (int i = 1; i <= 12; i++)
        a[i] = code[i - 1] - '0';

    cout << "Received Hamming Code: ";
    for (int i = 1; i <= 12; i++)
        cout << a[i];

    // Calculate error position
    int error = 0;

    for (int p = 1; p <= 8; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= 12; i++) {
            if (i & p)
                parity ^= a[i];
        }

        if (parity)
            error += p;
    }

    if (error == 0) {
        cout << "\nNo error detected!";
    }
    else if (error <= 12) {
        cout << "\nError detected at position: " << error;
        a[error] ^= 1;
        cout << "\nError corrected!";
    }
    else {
        cout << "\nInvalid error position!";
    }

    if (error <= 12) {
        cout << "\nCorrected Code: ";
        for (int i = 1; i <= 12; i++)
            cout << a[i];

        // Extract original 8 data bits
        int pos[] = {3, 5, 6, 7, 9, 10, 11, 12};
        unsigned char value = 0;

        for (int i = 0; i < 8; i++)
            value = (value << 1) | a[pos[i]];

        cout << "\nOriginal ASCII Character: " << value;
        cout << "\nASCII Value: " << (int)value;
    }

    cout << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
