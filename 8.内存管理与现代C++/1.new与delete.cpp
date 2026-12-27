#include <iostream>
using namespace std;

int main() {
    int* p = new int(42);             // 单个对象配对 delete
    cout << "*p = " << *p << endl;
    delete p;
    p = nullptr;                      // 释放后置空，避免悬垂指针

    int* arr = new int[3]{1, 2, 3};   // 数组配对 delete[]
    for (int i = 0; i < 3; i++) cout << arr[i] << " ";
    cout << endl;
    delete[] arr;
    return 0;
}
