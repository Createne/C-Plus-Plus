/**
【函数声明（函数原型）】
定义：只写返回值类型、函数名与形参列表并以分号结尾，不写函数体。
作用：让编译器在函数定义之前就知道如何调用，便于按需组织代码顺序。
注意事项：
1. 定义写在调用之后必须先声明，且声明与定义的返回值、参数列表要一致；
2. 头文件里放声明，.cpp 里放定义。

【形参】
定义：函数定义时列出的、接收调用方传入实参的变量。
作用：把外部数据传入函数，让函数按参数完成特定功能。
注意事项：
1. 值传递的形参是实参副本，函数内修改不影响外部；
2. 较大的只读参数建议传 const 引用，避免拷贝开销。
*/

#include <iostream>
// 只引入需要的名字，避免自定义 swap 与 std::swap 产生重载歧义
using std::cout;
using std::endl;

int swap(int a, int b);   // 函数声明：定义在 main 之后，必须先声明

int main()
{
    int num1 = 10;
    int num2 = 20;
    swap(num1, num2);
    // 这里 num1、num2 依然是 10 和 20，因为 swap 接收的是值拷贝

    return 0;
}

int swap(int a, int b)
{
    cout << "a=" << a << "  " << "b=" << b << endl;

    int temp = a;
    a = b;
    b = temp;

    cout << "a=" << a << "  " << "b=" << b << endl;

    return 0;
}
