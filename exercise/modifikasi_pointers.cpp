#include <iostream>
#include <string>
using namespace std;

int main() {
    int a = 29;
    int b = 19;

    int* ptrA = &a;
    int* ptrB = &b;

    int swapA = *ptrB;
    int swapB = *ptrA;

    *ptrA = swapA;
    *ptrB = swapB;
    cout << "After swapping: a = " << a << ", b = " << b;


    return 0;

}