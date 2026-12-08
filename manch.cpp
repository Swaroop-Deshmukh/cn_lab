
#include <iostream>
using namespace std;

int main()
{
    string data;

    cout << "Enter binary data: ";
    cin >> data;

    cout << "Manchester Encoding: ";

    for (int i = 0; i < data.length(); i++)
    {
        if (data[i] == '1')
        {
            cout << "-5 +5 ";
        }
        else
        {
            cout << "+5 -5 ";
        }
    }

    return 0;
}
