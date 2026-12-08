
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

vector<SOCKET> clients;
CRITICAL_SECTION clientsLock;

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

// Send message to all connected clients
void broadcastMessage(const string& msg) {
    EnterCriticalSection(&clientsLock);

    for (SOCKET s : clients) {
        sendAll(s, msg);
    }

    LeaveCriticalSection(&clientsLock);
}

struct ClientInfo {
    SOCKET socket;
    int id;
};

// Thread function: handles one client
DWORD WINAPI handleClient(LPVOID param) {
    ClientInfo* info = (ClientInfo*)param;

    SOCKET client = info->socket;
    int id = info->id;

    delete info;

    char buffer[1024];
    string pending;

    cout << "Client " << id << " connected.\n";

    while (true) {
        int n = recv(client, buffer, sizeof(buffer), 0);

        if (n <= 0)
            break;

        pending.append(buffer, n);

        size_t pos;

        while ((pos = pending.find('\n')) != string::npos) {
            string message = pending.substr(0, pos);
            pending.erase(0, pos + 1);

            if (message == "/quit")
                goto disconnect;

            string fullMessage =
                "Client " + to_string(id) + ": "
                + message + "\n";

            cout << fullMessage;
            broadcastMessage(fullMessage);
        }
    }

disconnect:

    EnterCriticalSection(&clientsLock);

    for (int i = 0; i < (int)clients.size(); i++) {
        if (clients[i] == client) {
            clients.erase(clients.begin() + i);
            break;
        }
    }

    LeaveCriticalSection(&clientsLock);

    closesocket(client);

    cout << "Client " << id << " disconnected.\n";

    return 0;
}

int main() {
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    InitializeCriticalSection(&clientsLock);

    SOCKET serverSocket =
        socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8087);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket,
         (sockaddr*)&serverAddr,
         sizeof(serverAddr));

    listen(serverSocket, 5);

    cout << "Chat server waiting for clients...\n";

    int id = 0;

    while (true) {
        SOCKET client = accept(serverSocket, NULL, NULL);

        if (client == INVALID_SOCKET)
            continue;

        id++;

        EnterCriticalSection(&clientsLock);
        clients.push_back(client);
        LeaveCriticalSection(&clientsLock);

        ClientInfo* info = new ClientInfo;
        info->socket = client;
        info->id = id;

        HANDLE threadHandle = CreateThread(
            NULL, 0, handleClient, info, 0, NULL
        );

        if (threadHandle != NULL) {
            CloseHandle(threadHandle);
        } else {
            delete info;

            EnterCriticalSection(&clientsLock);
            clients.pop_back();
            LeaveCriticalSection(&clientsLock);

            closesocket(client);
        }
    }

    closesocket(serverSocket);
    DeleteCriticalSection(&clientsLock);
    WSACleanup();

    return 0;
}
