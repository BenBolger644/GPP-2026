#include <iostream>
using namespace std;

int main()
{
    int b = 20;
    int *pb = &b;
    
    *pb = 30;
    cout << "New Value of b: " << b << endl;
}