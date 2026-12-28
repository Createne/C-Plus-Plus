/**
【引用的基本使用】
定义：引用是已存在变量的别名，语法为「数据类型& 别名 = 原变量」。
作用：提供比指针更安全、语法更简洁的别名，常用于函数参数与返回值。
注意事项：
1. 引用必须初始化且不能改绑到其它变量，不存在「空引用」；
2. 底层常由常量指针实现，但 sizeof(引用) 得到的是被引用对象的大小；
3. 绝不能返回局部变量的引用。
*/

#include <iostream>
using namespace std;

int main()
{
    int a = 10;
    int& ref = a;        // 引用是别名：必须初始化，且不能改绑到别的变量
    ref = 20;            // 改 ref 就是改 a
    cout << "a = " << a << ", ref = " << ref
         << ", 地址相同: " << (&a == &ref) << endl;

    // 一个变量可以有多个别名，它们都指向同一块内存
    int& alias = a;
    alias += 5;
    cout << "通过 alias 加 5 后，a = " << a << endl;

    // sizeof(引用) 得到的是被引用对象 int 的大小，不是指针大小
    cout << "sizeof(ref) = " << sizeof(ref)
         << ", sizeof(int) = " << sizeof(int) << endl;

    // int& r2;          // 错误：引用必须初始化
    // int b = 1; ref = &b; // 错误：不能改绑，这句是把 b 的地址赋给 a
    const int& cr = 30;  // const 引用可以绑定字面量（编译器生成临时变量）
    cout << "const 引用 cr = " << cr << endl;

    return 0;
}
