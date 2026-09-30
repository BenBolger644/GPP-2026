#include <iostream>
using namespace std;

int main() 
{
    int x = 5;
    int *px = &x;
    cout << "Address of x: " << px << endl;
    cout << "Value of x: " << *px << endl;
    return 0;
}