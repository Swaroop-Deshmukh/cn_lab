
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8081);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));
    listen(s, 1);

    cout << "Waiting for client...\n";
    SOCKET c = accept(s, NULL, NULL);

    ofstream file("received.txt", ios::binary);
    char buffer[1024];
    int n;

    while ((n = recv(c, buffer, sizeof(buffer), 0)) > 0)
        file.write(buffer, n);

    file.close();
    cout << "File received successfully!\n";

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
