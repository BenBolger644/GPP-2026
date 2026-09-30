#include <iostream>
using namespace std;

int main()
{
    int *dynamicArray = new int[5]; //Allocate memory for 5 integers

    for (int i = 0; i < 5; i++)
    {
        dynamicArray[i] = i + 1;
    }

    // Added this for statement so a snippet is printed letting me know everything is working
    for (int i = 0; i < 5; i++)
    {
        cout << "dynamicArray[" << i << "] = " << dynamicArray[i] << endl;
    }

    delete[] dynamicArray; // Free the memory
    dynamicArray = nullptr; // Added this line to avoid a dangling pointer

    return 0;
}