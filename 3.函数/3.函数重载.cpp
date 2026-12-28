/**
【函数重载】
定义：同一作用域内允许多个同名函数共存，只要参数列表（个数、类型或顺序）不同。
作用：用同一个直观的函数名处理不同类型或数量的数据，如 add(int) 与 add(double)。
注意事项：
1. 仅返回值不同不能构成重载；
2. 默认参数可能让两个重载版本的调用产生二义性；
3. 实参需要隐式转换时按匹配度择优，若存在多个同等匹配会编译报错。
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
