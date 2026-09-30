#include <iostream>
using namespace std;

int main()
{
    int arr[3] = {10, 20, 30};
    int *pArr = arr; // array name gives the address of arr[0]

    for (int i =0; i < 3; i++)
    {
        cout << "Element " << i << " is: " << *(pArr + i) << " at address " << (pArr + i) << endl;
    }
}