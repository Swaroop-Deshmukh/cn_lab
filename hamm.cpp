
#include <iostream>
using namespace std;

int main() {
    int a[8], r[8], error;

    cout << "Enter 4 data bits: ";
    cin >> a[3] >> a[5] >> a[6] >> a[7];

    // Calculate parity bits
    a[1] = a[3] ^ a[5] ^ a[7];
    a[2] = a[3] ^ a[6] ^ a[7];
    a[4] = a[5] ^ a[6] ^ a[7];

    cout << "\nGenerated Hamming Code: ";
    for (int i = 1; i <= 7; i++)
        cout << a[i];

    // Simulate transmission error
    cout << "\n\nEnter error position (0 for no error, 1-7): ";
    cin >> error;

    if (error >= 1 && error <= 7)
        a[error] = a[error] ^ 1;

    cout << "Received Code: ";
    for (int i = 1; i <= 7; i++)
        cout << a[i];

    // Calculate syndrome bits
    r[1] = a[1] ^ a[3] ^ a[5] ^ a[7];
    r[2] = a[2] ^ a[3] ^ a[6] ^ a[7];
    r[4] = a[4] ^ a[5] ^ a[6] ^ a[7];

    int position = r[1] + r[2] * 2 + r[4] * 4;

    if (position == 0)
        cout << "\n\nNo error detected!";
    else {
        cout << "\n\nError detected at position: " << position;
        a[position] = a[position] ^ 1;
        cout << "\nCorrected Code: ";
        for (int i = 1; i <= 7; i++)
            cout << a[i];
    }

    cout << endl;
    return 0;
}
