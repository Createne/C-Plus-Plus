/**
 * 【函数指针】
 * 定义：函数指针是保存函数入口地址的变量，语法如「int (*fp)(int, int)」。
 * 原理：函数名在表达式中会转换为地址，可通过 (*fp)(参数) 或 fp(参数) 间接调用；
 *       把函数指针作为形参，就能在运行时决定调用哪个函数。
 * 作用：实现回调机制与策略切换，是事件处理、自定义比较等功能的底层基础。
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
