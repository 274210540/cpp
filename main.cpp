#include<iostream>
using namespace std;
int main()
{
    short short_value=0;
    cin >> short_value;
    while(short_value != 42)
    {
        cin >> short_value;
        cout << "short_value: " << short_value << endl;
    }
    return 0;
}