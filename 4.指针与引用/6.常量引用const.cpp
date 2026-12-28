/**
【常量引用 const】
定义：用 const 修饰的引用（const int&），只能只读地绑定对象或临时值。
作用：作函数参数时既避免拷贝大对象，又能防止函数内部误改实参。
注意事项：
1. 普通引用不能绑定字面量，const 引用可以，编译器会生成临时变量承接并延长其生命周期；
2. 但让 const 引用指向函数内局部变量的成员以外的新临时对象并返回，仍会得到悬空引用。
*/

#include <iostream>
using namespace std;

void showValue(const int& v)
{
    // v += 10;  // 错误：const 引用不可修改
    cout << v << endl;
}

int main()
{
    // int& ref = 10;  错误：引用本身需要合法的内存空间
    // 加上 const 后编译器优化为：int temp = 10; const int& ref = temp;
    const int& ref = 10;
    // ref = 100;      // 错误：加入 const 后不可修改
    cout << ref << endl;

    // 函数中利用常量引用防止误操作修改实参
    int a = 10;
    showValue(a);

    return 0;
}
