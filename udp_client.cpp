
#include <iostream>
#include <fstream>
#include <cstring>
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

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    for (int i = 0; i < 4; i++) {
        string filename;
        cout << "Enter file name: ";
        cin >> filename;

        ifstream file(filename, ios::binary);

        if (!file) {
            cout << "File not found!\n";
            continue;
        }

        Packet p{};

        p.type = 0;
        strcpy(p.filename, filename.c_str());

        sendto(s, (char*)&p, sizeof(p), 0,
               (sockaddr*)&server, sizeof(server));

        while (file) {
            p = Packet{};
            file.read(p.data, sizeof(p.data));
            p.size = (int)file.gcount();

            if (p.size > 0) {
                p.type = 1;
                sendto(s, (char*)&p, sizeof(p), 0,
                       (sockaddr*)&server, sizeof(server));
            }
        }

        p = Packet{};
        p.type = 2;

        sendto(s, (char*)&p, sizeof(p), 0,
               (sockaddr*)&server, sizeof(server));

        file.close();
        cout << "File sent: " << filename << endl;
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
