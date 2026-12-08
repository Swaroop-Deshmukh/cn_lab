
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); 

    connect(s, (sockaddr*)&addr, sizeof(addr));

    send(s, "Hello", 5, 0);
    cout << "Hello sent to server!\n";

    char msg[100] = {};
    recv(s, msg, sizeof(msg), 0);
    cout << "Server: " << msg << endl;

    closesocket(s);
    WSACleanup();
    return 0;
}
