/**
 * 【递归函数】
 * 定义：在函数体内调用自身的函数称为递归函数。
 * 原理：每次调用把问题拆成规模更小的同类子问题，直到命中递归出口（终止条件）后逐层返回；
 *       缺少出口或层数过深会导致栈溢出。
 * 作用：简洁表达阶乘、斐波那契、树遍历等具有自相似结构的问题。
 */

#include <iostream>
using namespace std;

// 递归：函数自己调用自己，必须有明确的终止条件（递归出口）
int factorial(int n)
{
    if (n <= 1)
    {
        return 1;
    }
    return n * factorial(n - 1);
}

int main()
{
    for (int i = 1; i <= 5; i++)
    {
        cout << i << "! = " << factorial(i) << endl;
    }

    return 0;
}
