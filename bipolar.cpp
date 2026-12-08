
#include <iostream>
using namespace std;

int main()
{
    string data;
    int voltage = 1;

    cout << "Enter binary data: ";
    cin >> data;

    cout << "Bipolar AMI Encoding: ";

    for (int i = 0; i < data.length(); i++)
    {
        if (data[i] == '1')
        {
            if (voltage == 1)
            {
                cout << "+5 ";
                voltage = -1;
            }
            else
            {
                cout << "-5 ";
                voltage = 1;
            }
        }
        else
        {
            cout << "0 ";
        }
    }

    return 0;
}
