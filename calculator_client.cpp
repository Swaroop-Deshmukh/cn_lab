
#include <iostream>
#include <winsock2.h>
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
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&addr, sizeof(addr));

    Request r{};

    cout << "1. Arithmetic Calculator\n";
    cout << "2. Trigonometry Calculator\n";
    cout << "Enter choice: ";
    cin >> r.type;

    if (r.type == 1) {
        cout << "\n1. Addition\n2. Subtraction\n";
        cout << "3. Multiplication\n4. Division\n";
        cout << "Enter operation: ";
        cin >> r.op;

        cout << "Enter two numbers: ";
        cin >> r.a >> r.b;
    }
    else if (r.type == 2) {
        cout << "\n1. Sin\n2. Cos\n3. Tan\n";
        cout << "Enter operation: ";
        cin >> r.op;

        cout << "Enter angle in degrees: ";
        cin >> r.a;
        r.b = 0;
    }
    else {
        cout << "Invalid choice\n";
        closesocket(s);
        WSACleanup();
        return 0;
    }

    send(s, (char*)&r, sizeof(r), 0);

    double result;
    recv(s, (char*)&result, sizeof(result), 0);

    cout << "Result = " << result << endl;

    closesocket(s);
    WSACleanup();
    return 0;
}
