
#include <iostream>
using namespace std;

int main()
{
    string data;
    int voltage = -1;

    cout << "Enter binary data: ";
    cin >> data;

    cout << "NRZ Inverted Encoding: ";

    for (int i = 0; i < data.length(); i++)
    {
        if (data[i] == '1')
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
    }

    return 0;
}
