/**
 * 【new 与 delete】
 * 定义：new 在堆（自由存储区）上动态创建对象并返回指针，delete 释放该对象占用的内存。
 * 原理：单个对象用 new / delete 配对，数组用 new[] / delete[] 配对，混用会导致未定义行为；
 *       释放后的指针成为悬垂指针，应置为 nullptr。
 * 作用：在运行时才确定大小或数量的场景下申请内存；现代 C++ 更推荐智能指针自动管理。
 */

#include <iostream>
using namespace std;

int main()
{
    int* p = new int(42);             // 单个对象配对 delete
    cout << "*p = " << *p << endl;
    delete p;
    p = nullptr;                      // 释放后置空，避免悬垂指针

    int* arr = new int[3]{1, 2, 3};   // 数组配对 delete[]
    for (int i = 0; i < 3; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
    delete[] arr;

    return 0;
}
