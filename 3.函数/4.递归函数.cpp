/**
【递归函数】
定义：在函数体内调用自身的函数称为递归函数。
作用：简洁表达阶乘、斐波那契、树遍历等具有自相似结构的问题。
注意事项：
1. 必须有明确的递归出口，否则无限递归导致栈溢出；
2. 每次调用都占用栈帧，能轻松用循环解决时优先用循环；
3. 斐波那契这类重叠子问题直接递归效率极低，宜改用递推或记忆化。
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
