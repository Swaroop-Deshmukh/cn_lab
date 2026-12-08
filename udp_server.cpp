
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

struct Packet {
    int type;
    int size;
    char filename[100];
    char data[1024];
};

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    cout << "UDP Server waiting for files...\n";

    for (int i = 0; i < 4; i++) {
        Packet p{};
        int len = sizeof(client);

        recvfrom(s, (char*)&p, sizeof(p), 0,
                 (sockaddr*)&client, &len);

        ofstream file(p.filename, ios::binary);
        cout << "Receiving: " << p.filename << endl;

        while (true) {
            recvfrom(s, (char*)&p, sizeof(p), 0,
                     (sockaddr*)&client, &len);

            if (p.type == 2)
                break;

            if (p.type == 1)
                file.write(p.data, p.size);
        }

        file.close();
        cout << "File received successfully!\n";
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
