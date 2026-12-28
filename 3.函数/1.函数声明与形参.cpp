/**
【函数声明与形参】
定义：函数是完成特定功能的代码块；形参是函数定义时列出的、接收调用参数的变量。
作用：拆分复杂任务、复用代码，并明确调用时需传入的参数与返回值类型。
注意事项：定义在调用之后的函数必须先写声明（原型），且声明与定义的返回值、参数列表要一致；值传递的形参是实参副本，函数内修改不影响外部；较大的只读参数建议传 const 引用。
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
