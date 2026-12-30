#include <iostream>
#include <cmath>
using namespace std;
int main()
{
    cout << " Hello " << endl;
    cout << 123.456789 << endl;
    cout.width(10);
    cout << "Hello" << endl;
    cout.width(10);
    cout.fill('*');
    cout << "Hello" << endl;
    cout.precision(8);
    cout << 123.456789 << endl;
    cout.width(12);
    cout.fill('%');
    cout.setf(ios::left);
    cout << 123.456789 << endl;
    cout.fill(' ');
    cout.setf(ios::right);
    cout.precision(4);
    for (double x = 2.0; x <= 5; x++)
    {
        cout.width(7);
        cout << x;
        cout.width(12);
        cout << sqrt(x);
        cout.width(7);
        cout << x * x << endl;
    }
    return 0;
}