
#include <iostream>
using namespace std;

int main()
{
    string data;

    cout << "Enter binary data: ";
    cin >> data;

    cout << "\nUnipolar NRZ: ";
    for (char bit : data)
    {
        if (bit == '1')
            cout << "+5 ";
        else
            cout << "0 ";
    }

    cout << "\nPolar NRZ: ";
    for (char bit : data)
    {
        if (bit == '1')
            cout << "+5 ";
        else
            cout << "-5 ";
    }

    return 0;
}
