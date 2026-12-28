/**
 * 【常量引用 const】
 * 定义：用 const 修饰的引用（const int&），只能只读地绑定对象或临时值。
 * 原理：普通引用必须绑定有合法内存的对象；const 引用可绑定字面量，
 *       编译器会生成临时变量承接，并禁止通过该引用修改绑定对象。
 * 作用：作函数参数时既能避免拷贝大对象，又能防止函数内部误改实参。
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
