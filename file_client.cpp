
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8081);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&addr, sizeof(addr));

    ifstream file("sample.txt", ios::binary);
    char buffer[1024];

    while (file) {
        file.read(buffer, sizeof(buffer));
        int n = (int)file.gcount();
        if (n > 0)
            send(s, buffer, n, 0);
    }

    file.close();
    shutdown(s, SD_SEND);

    cout << "File sent successfully!\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
