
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
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Server waiting for client...\n";

    SOCKET client = accept(s, NULL, NULL);

    char buffer[1024] = {0};
    recv(client, buffer, sizeof(buffer), 0);

    cout << "Received Data: " << buffer << endl;

    string data = buffer;
    string generator = "1011";

    for (int i = 0; i <= (int)data.length() - 4; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < 4; j++)
                data[i+j] = (data[i+j] == generator[j]) ? '0' : '1';
        }
    }

    if (data.find('1') == string::npos)
        cout << "No Error Detected!\n";
    else
        cout << "Error Detected!\n";

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
