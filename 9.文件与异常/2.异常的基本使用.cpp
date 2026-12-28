/**
 * 【异常的基本使用】
 * 定义：异常是程序运行时用 throw 抛出的错误对象，由 try / catch 捕获并处理。
 * 原理：throw 后当前函数执行立即中断，沿调用栈向上寻找匹配的 catch 子句；
 *       捕获标准异常基类 const exception& 后可用 what() 读取错误信息，避免程序直接崩溃。
 * 作用：把错误处理与正常业务逻辑分开，安全报告除零、越界、文件打开失败等运行时错误。
 */

#include <iostream>
#include <stdexcept>
using namespace std;

int divide(int a, int b)
{
    if (b == 0)
    {
        throw runtime_error("除数不能为 0");
    }
    return a / b;
}

int main()
{
    try
    {
        cout << divide(10, 2) << endl;
        cout << divide(10, 0) << endl;
    }
    catch (const exception& e)     // 捕获标准异常基类
    {
        cout << "捕获异常: " << e.what() << endl;
    }

    return 0;
}
