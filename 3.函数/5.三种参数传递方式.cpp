/**
【三种参数传递方式】
定义：函数调用时实参传给形参有三种方式：值传递、指针传递（地址传递）和引用传递。
作用：值传递保护实参不被修改；指针传递可修改外部变量并允许传入空指针；引用传递语法简洁且无需判空。
注意事项：值传递会拷贝整个对象，传大型 struct/class 开销大；指针可能为空，解引用前必须判空；
          函数若不需要修改实参，优先用 const 引用，兼顾效率与安全。
*/
#include <iostream>
using namespace std;

// 值传递：n 是实参的副本，函数内修改不影响外部
void passByValue(int n)
{
    n = 100;
    cout << "  函数内副本 n = " << n << endl;
}

// 指针传递：接收地址，解引用后才能修改外部变量
void passByPointer(int* p)
{
    if (p != nullptr) // 必须先判空，否则 *p 会崩溃
    {
        *p = 200;
    }
}

// 引用传递：n 是外部变量的别名，直接修改原变量
void passByReference(int& n)
{
    n = 300;
}

int main()
{
    int a = 1;
    passByValue(a);
    cout << "值传递后 a = " << a << endl;

    passByPointer(&a);
    cout << "指针传递后 a = " << a << endl;

    passByReference(a);
    cout << "引用传递后 a = " << a << endl;

    passByPointer(nullptr); // 传空指针，函数内判空后安全跳过
    cout << "传入 nullptr 后 a = " << a << endl;

    return 0;
}
