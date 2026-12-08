
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8081);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    cout << "UDP Server waiting..." << endl;

    int len = sizeof(client);
    char buffer[1024] = {};

    recvfrom(s, buffer, sizeof(buffer), 0,
             (sockaddr*)&client, &len);

    cout << "Client: " << buffer << endl;

    sendto(s, "Hello Client", 13, 0,
           (sockaddr*)&client, len);

    closesocket(s);
    WSACleanup();

    return 0;
}
