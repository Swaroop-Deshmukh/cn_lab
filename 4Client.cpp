
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    string data = "110101101";

    cout << "Original Data: " << data << endl;

    string generator = "1011";
    string temp = data + "000";

    for (int i = 0; i <= (int)temp.length() - 4; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < 4; j++)
                temp[i+j] = (temp[i+j] == generator[j]) ? '0' : '1';
        }
    }

    string crc = temp.substr(temp.length()-3);
    string transmitted = data + crc;

    cout << "CRC Bits: " << crc << endl;
    cout << "Transmitted Data: " << transmitted << endl;

    send(s, transmitted.c_str(), transmitted.length(), 0);

    closesocket(s);
    WSACleanup();

    return 0;
}
