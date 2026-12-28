/**
【值传递】
定义：把实参的值复制一份传给形参，形参与实参是相互独立的对象。
作用：函数内修改形参不会影响外部实参，保护原始数据。
注意事项：
1. 传递大型 struct / class 会整体拷贝，开销较大；
2. 只读大对象宜用 const 引用。

【指针传递（地址传递）】
定义：把实参的地址传给指针形参，通过解引用间接访问原对象。
作用：可在函数内修改外部变量，并允许传入 nullptr 表示「无目标」。
注意事项：
1. 指针可能为空，解引用前必须判空；
2. 语法与可读性不如引用。

【引用传递】
定义：让形参成为实参的别名，形参与实参指向同一对象。
作用：既能修改外部变量，又无需拷贝，语法比指针简洁。
注意事项：
1. 实参须为左值，引用必须初始化且不能改绑；
2. 不需要修改实参时请加 const，兼顾效率与安全。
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
