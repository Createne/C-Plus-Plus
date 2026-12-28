/**
【new 与 delete】
定义：new 在堆（自由存储区）上动态创建对象并返回指针，delete 释放该对象占用的内存。
作用：在运行时才确定大小或数量的场景下申请内存；现代 C++ 更推荐智能指针自动管理。
注意事项：
1. new/delete 与 new[]/delete[] 必须配对，混用属于未定义行为；
2. delete 后指针成为悬垂指针，应立即置 nullptr；
3. 对空指针 delete 是安全的；
4. new 失败默认抛 bad_alloc；
5. 能用栈对象或智能指针就别手动 new。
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
