/**
【异常的基本使用】
定义：异常是程序运行时用 throw 抛出的错误对象，由 try / catch 捕获并处理。
作用：把错误处理与正常业务逻辑分开，安全报告除零、越界、文件打开失败等运行时错误。
注意事项：
1. catch 派生类要写在基类之前，且建议用 const 引用捕获以避免对象切片；
2. 找不到匹配 catch 会调用 std::terminate 直接终止程序；
3. 异常开销高于错误码，不应用来控制正常流程；
4. 析构函数不要抛异常。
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
