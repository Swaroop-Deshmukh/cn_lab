
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

volatile LONG running = 1;

// Send complete message
bool sendAll(SOCKET s, const string& msg) {
    int total = 0;

    while (total < (int)msg.size()) {
        int n = send(s, msg.c_str() + total,
                     (int)msg.size() - total, 0);

        if (n <= 0)
            return false;

        total += n;
    }

    return true;
}

// Thread function: receive messages
DWORD WINAPI receiveMessages(LPVOID param) {
    SOCKET s = *(SOCKET*)param;

    char buffer[1024];

    while (InterlockedCompareExchange(&running, 1, 1)) {
        int n = recv(s, buffer, sizeof(buffer), 0);

        if (n <= 0)
            break;

        cout << "\n" << string(buffer, n) << "You: " << flush;
    }

    InterlockedExchange(&running, 0);

    return 0;
}

int main() {
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket =
        socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8087);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket,
                (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR) {

        cout << "Connection failed!\n";

        closesocket(clientSocket);
        WSACleanup();

        return 1;
    }

    cout << "Connected to chat server!\n";
    cout << "Type /quit to exit.\n";

    HANDLE receiverThread = CreateThread(
        NULL, 0, receiveMessages,
        &clientSocket, 0, NULL
    );

    if (receiverThread == NULL) {
        cout << "Thread creation failed!\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string message;

    while (InterlockedCompareExchange(&running, 1, 1)) {
        cout << "You: ";

        if (!getline(cin, message))
            message = "/quit";

        if (message == "/quit") {
            sendAll(clientSocket, "/quit\n");
            break;
        }

        if (!sendAll(clientSocket, message + "\n"))
            break;
    }

    InterlockedExchange(&running, 0);

    shutdown(clientSocket, SD_SEND);

    WaitForSingleObject(receiverThread, INFINITE);

    CloseHandle(receiverThread);
    closesocket(clientSocket);

    WSACleanup();

    cout << "Disconnected from server.\n";

    return 0;
}
