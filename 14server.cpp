
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int choice;
    cout << "1. TCP Server\n";
    cout << "2. UDP Server\n";
    cout << "Enter choice: ";
    cin >> choice;

    SOCKET s = socket(AF_INET,
        choice == 1 ? SOCK_STREAM : SOCK_DGRAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(choice == 1 ? 8085 : 8086);

    bind(s, (sockaddr*)&addr, sizeof(addr));

    char buffer[1024];

    if (choice == 1) {
        listen(s, 1);

        cout << "TCP Server waiting...\n";

        SOCKET c = accept(s, NULL, NULL);

        int n;
        while ((n = recv(c, buffer, sizeof(buffer), 0)) > 0) {
            cout << "TCP Received: ";
            cout.write(buffer, n);
            cout << endl;
        }

        closesocket(c);
    }
    else if (choice == 2) {
        cout << "UDP Server waiting...\n";

        sockaddr_in client{};
        int len = sizeof(client);

        int n = recvfrom(s, buffer, sizeof(buffer), 0,
            (sockaddr*)&client, &len);

        if (n > 0) {
            cout << "UDP Received: ";
            cout.write(buffer, n);
            cout << endl;
        }
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
