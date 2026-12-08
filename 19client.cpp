
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

volatile LONG running = 1;

struct ClientData {
    SOCKET socket;
    sockaddr_in serverAddr;
};

// Receiving thread
DWORD WINAPI receiveMessages(LPVOID param) {
    ClientData* data = (ClientData*)param;

    SOCKET s = data->socket;
    char buffer[1024];

    while (InterlockedCompareExchange(&running, 1, 1)) {
        sockaddr_in from{};
        int fromLen = sizeof(from);

        int n = recvfrom(s, buffer, sizeof(buffer), 0,
                         (sockaddr*)&from, &fromLen);

        if (n > 0) {
            cout << "\n" << string(buffer, n)
                 << "\nYou: " << flush;
        }
    }

    return 0;
}

// Sending thread
DWORD WINAPI sendMessages(LPVOID param) {
    ClientData* data = (ClientData*)param;

    SOCKET s = data->socket;
    sockaddr_in server = data->serverAddr;

    string message;

    while (InterlockedCompareExchange(&running, 1, 1)) {
        cout << "You: ";

        if (!getline(cin, message))
            message = "/quit";

        if (message == "/quit") {
            string quit = "QUIT";

            sendto(s, quit.c_str(), (int)quit.size(), 0,
                   (sockaddr*)&server, sizeof(server));

            InterlockedExchange(&running, 0);
            break;
        }

        string fullMessage = "MSG:" + message;

        sendto(s, fullMessage.c_str(),
               (int)fullMessage.size(), 0,
               (sockaddr*)&server, sizeof(server));
    }

    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket =
        socket(AF_INET, SOCK_DGRAM, 0);

    if (clientSocket == INVALID_SOCKET) {
        cout << "Socket creation failed!\n";
        WSACleanup();
        return 1;
    }

    // Prevent receiver thread from blocking forever
    DWORD timeout = 500;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    ClientData data;
    data.socket = clientSocket;

    data.serverAddr.sin_family = AF_INET;
    data.serverAddr.sin_port = htons(8088);
    data.serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    string name;

    cout << "Enter your name: ";
    getline(cin, name);

    string joinMessage = "JOIN:" + name;

    sendto(clientSocket, joinMessage.c_str(),
           (int)joinMessage.size(), 0,
           (sockaddr*)&data.serverAddr,
           sizeof(data.serverAddr));

    cout << "Connected to UDP chat server!\n";
    cout << "Type /quit to exit.\n";

    HANDLE receiver = CreateThread(
        NULL, 0, receiveMessages, &data, 0, NULL
    );

    HANDLE sender = CreateThread(
        NULL, 0, sendMessages, &data, 0, NULL
    );

    if (receiver == NULL || sender == NULL) {
        cout << "Thread creation failed!\n";
        InterlockedExchange(&running, 0);
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    WaitForSingleObject(sender, INFINITE);

    InterlockedExchange(&running, 0);

    WaitForSingleObject(receiver, INFINITE);

    CloseHandle(sender);
    CloseHandle(receiver);

    closesocket(clientSocket);
    WSACleanup();

    cout << "Disconnected from chat.\n";

    return 0;
}
