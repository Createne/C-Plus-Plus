/**
 * 【函数模板】
 * 定义：函数模板是用类型参数（template <typename T>）编写的通用函数蓝图。
 * 原理：调用时编译器根据实参类型自动推导 T，并生成对应类型的函数实例（模板实例化），
 *       一份源码即可服务于 int、double 等多种类型。
 * 作用：避免为不同数据类型重复编写逻辑相同的函数，实现类型无关的代码复用。
 */

#include <iostream>
using namespace std;

template <typename T>
T myMax(T a, T b)
{
    return a > b ? a : b;   // 编译器按实参自动推导 T
}

int main()
{
    cout << myMax(3, 5) << endl;
    cout << myMax(3.5, 1.2) << endl;

    return 0;
}
