/**
 * 【引用做函数参数】
 * 定义：把形参声明为引用类型（如 int&），使形参成为实参的别名。
 * 原理：值传递会拷贝一份实参，函数内改的是副本；引用传递不拷贝，
 *       函数内对形参的修改直接作用于调用处的原变量。
 * 作用：让函数能真正交换或修改外部变量，同时避免拷贝大对象带来的开销。
 */

#include <iostream>
using namespace std;

void swapByValue(int a, int b)
{
    int t = a;
    a = b;
    b = t;
}

void swapByRef(int& a, int& b)
{
    int t = a;
    a = b;
    b = t;
}

int main()
{
    int x = 10;
    int y = 20;

    swapByValue(x, y);
    cout << "值传递后: x = " << x << ", y = " << y << endl;

    swapByRef(x, y);
    cout << "引用传递后: x = " << x << ", y = " << y << endl;

    return 0;
}
