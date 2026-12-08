
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));
    listen(s, 1);

    cout << "Waiting for client...\n";
    SOCKET c = accept(s, NULL, NULL);

    char msg[100] = {};
    recv(c, msg, sizeof(msg), 0);
    cout << "Client: " << msg << endl;

    send(c, "Hello", 5, 0);
    cout << "Hello sent to client!\n";

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
