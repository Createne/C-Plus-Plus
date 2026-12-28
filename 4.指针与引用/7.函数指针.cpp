/**
【函数指针】
定义：函数指针是保存函数入口地址的变量，语法如「int (*fp)(int, int)」。
作用：实现回调机制与策略切换，是事件处理、自定义比较等功能的底层基础。
注意事项：
1. 括号不能省：int* fp(int, int) 是「返回 int* 的函数」而不是函数指针；
2. 调用前要确认 fp 非空；
3. 现代 C++ 多数场景可用 std::function 或 lambda 替代，更简洁安全。
*/

#include <iostream>
using namespace std;

int add(int a, int b)
{
    return a + b;
}

int sub(int a, int b)
{
    return a - b;
}

// 通过函数指针调用不同函数，常用于回调
int calc(int (*op)(int, int), int a, int b)
{
    return op(a, b);
}

int main()
{
    int (*fp)(int, int) = add;   // fp 指向 add
    cout << "fp(3, 2) = " << fp(3, 2) << endl;
    cout << "calc(sub) = " << calc(sub, 3, 2) << endl;

    return 0;
}
