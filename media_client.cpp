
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
    addr.sin_port = htons(8083);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&addr, sizeof(addr));

    string filename;
    cout << "Enter file name: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "File not found!\n";
        closesocket(s);
        WSACleanup();
        return 0;
    }

    char buffer[4096];

    while (file) {
        file.read(buffer, sizeof(buffer));
        int n = (int)file.gcount();

        int sent = 0;
        while (sent < n) {
            int result = send(s, buffer + sent, n - sent, 0);
            if (result <= 0) {
                cout << "Transfer failed!\n";
                file.close();
                closesocket(s);
                WSACleanup();
                return 1;
            }
            sent += result;
        }
    }

    file.close();
    shutdown(s, SD_SEND);

    cout << "File sent successfully!\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
