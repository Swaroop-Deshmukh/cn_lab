
#include <iostream>
#include <winsock2.h>
#include <cmath>
using namespace std;

struct Request {
    int type, op;
    double a, b;
};

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8082);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));
    listen(s, 1);

    cout << "Calculator server waiting...\n";
    SOCKET c = accept(s, NULL, NULL);

    Request r{};
    recv(c, (char*)&r, sizeof(r), 0);

    double result = 0;

    if (r.type == 1) {
        switch (r.op) {
            case 1: result = r.a + r.b; break;
            case 2: result = r.a - r.b; break;
            case 3: result = r.a * r.b; break;
            case 4:
                if (r.b == 0) {
                    cout << "Division by zero is not allowed\n";
                    closesocket(c);
                    closesocket(s);
                    WSACleanup();
                    return 0;
                }
                result = r.a / r.b;
                break;
        }
    }
    else {
        double angle = r.a * 3.14159265 / 180.0;

        switch (r.op) {
            case 1: result = sin(angle); break;
            case 2: result = cos(angle); break;
            case 3: result = tan(angle); break;
        }
    }

    send(c, (char*)&result, sizeof(result), 0);
    cout << "Calculation completed!\n";

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
