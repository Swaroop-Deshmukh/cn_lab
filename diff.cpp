
#include <iostream>
using namespace std;

int main()
{
    string data;
    int voltage = 1;  // Initially HIGH (+5V)

    cout << "Enter binary data: ";
    cin >> data;

    cout << "Differential Manchester Encoding: ";

    for (int i = 0; i < data.length(); i++)
    {
        if (data[i] == '0')
        {
            voltage = -voltage;
        }
        else
        {
            voltage = voltage;
        }

        if (voltage == 1)
        {
            cout << "+5 ";
        }
        else
        {
            cout << "-5 ";
        }

        voltage = -voltage;

        if (voltage == 1)
        {
            cout << "+5 | ";
        }
        else
        {
            cout << "-5 | ";
        }
    }

    return 0;
}
