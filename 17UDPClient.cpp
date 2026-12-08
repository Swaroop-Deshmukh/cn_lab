
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8081);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    char message[] = "Hello UDP Server";

    sendto(s, message, sizeof(message), 0,
           (sockaddr*)&server, sizeof(server));

    char buffer[1024] = {};
    int len = sizeof(server);

    recvfrom(s, buffer, sizeof(buffer), 0,
             (sockaddr*)&server, &len);

    cout << "Server: " << buffer << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
