
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

struct Client {
    sockaddr_in address;
    string name;
};

vector<Client> clients;

bool sameClient(sockaddr_in a, sockaddr_in b) {
    return a.sin_addr.s_addr == b.sin_addr.s_addr &&
           a.sin_port == b.sin_port;
}

int findClient(sockaddr_in address) {
    for (int i = 0; i < (int)clients.size(); i++) {
        if (sameClient(clients[i].address, address))
            return i;
    }
    return -1;
}

void broadcastMessage(SOCKET s, const string& message,
                      sockaddr_in sender) {
    for (int i = 0; i < (int)clients.size(); i++) {
        if (!sameClient(clients[i].address, sender)) {
            sendto(s, message.c_str(), (int)message.size(), 0,
                   (sockaddr*)&clients[i].address,
                   sizeof(clients[i].address));
        }
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket =
        socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8088);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddr,
             sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Bind failed!\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "UDP Chat Server started on port 8088...\n";

    char buffer[1024];

    while (true) {
        sockaddr_in sender{};
        int senderLen = sizeof(sender);

        int n = recvfrom(serverSocket, buffer,
                         sizeof(buffer), 0,
                         (sockaddr*)&sender, &senderLen);

        if (n <= 0)
            continue;

        string message(buffer, n);

        // New client joins
        if (message.find("JOIN:") == 0) {
            if (findClient(sender) == -1) {
                string name = message.substr(5);

                Client c;
                c.address = sender;
                c.name = name;
                clients.push_back(c);

                cout << name << " joined the chat.\n";

                broadcastMessage(serverSocket,
                                 name + " joined the chat.",
                                 sender);
            }
        }

        // Client sends a chat message
        else if (message.find("MSG:") == 0) {
            int index = findClient(sender);

            if (index != -1) {
                string chat = clients[index].name +
                              ": " + message.substr(4);

                cout << chat << "\n";

                broadcastMessage(serverSocket, chat, sender);
            }
        }

        // Client leaves
        else if (message == "QUIT") {
            int index = findClient(sender);

            if (index != -1) {
                string name = clients[index].name;

                clients.erase(clients.begin() + index);

                cout << name << " left the chat.\n";

                broadcastMessage(serverSocket,
                                 name + " left the chat.",
                                 sender);
            }
        }
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
