/**
 * 【函数重载】
 * 定义：同一作用域内允许多个同名函数共存，只要参数列表不同（个数、类型或顺序不同）。
 * 原理：编译器根据调用时实参的类型与个数选择最匹配的版本（重载决议）；
 *       仅返回值不同不能构成重载。
 * 作用：用同一个直观的函数名处理不同类型或数量的数据，如 add(int) 与 add(double)。
 */

#include <iostream>
using namespace std;

// 同名函数：参数个数或类型不同即可重载；仅返回值不同不能重载
int add(int a, int b)
{
    return a + b;
}

double add(double a, double b)
{
    return a + b;
}

int add(int a, int b, int c)
{
    return a + b + c;
}

int main()
{
    cout << add(1, 2) << endl;
    cout << add(1.5, 2.5) << endl;
    cout << add(1, 2, 3) << endl;

    return 0;
}
