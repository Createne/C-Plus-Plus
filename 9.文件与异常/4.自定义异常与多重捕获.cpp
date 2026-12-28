/**
【自定义异常】
定义：继承 std::exception（或其它类型）定义自己的异常类，重写 what() 返回错误信息。
作用：用异常类型区分除零、参数越界、文件打不开等错误，让调用方按需分别处理。
注意事项：捕获异常建议用 const 引用，避免对象切片和拷贝开销；析构函数不要抛异常；
    除零前应主动检查并抛出有意义的异常，而非依赖硬件除零（那是未定义行为）。

【多重捕获】
定义：在 try 后连续写多个 catch，按出现顺序依次匹配抛出的异常。
作用：对不同类型错误分别处理，让错误信息更精确。
注意事项：catch 派生类必须写在基类之前，否则基类先捕获导致后面的派生类 catch 永不执行；
    没有匹配的 catch 会调用 std::terminate 终止程序。
*/
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;
class DivideByZero : public runtime_error
{
public:
    DivideByZero() : runtime_error("除数不能为 0") {}
};
class OutOfRange : public out_of_range
{
public:
    OutOfRange(int idx, int size)
        : out_of_range("下标越界: " + to_string(idx) + ", 有效范围 0~" + to_string(size - 1)) {}
};
double divide(int a, int b)
{
    if (b == 0)
    {
        throw DivideByZero();
    }
    return static_cast<double>(a) / b;
}
int getAt(const int* arr, int size, int idx)
{
    if (idx < 0 || idx >= size)
    {
        throw OutOfRange(idx, size);
    }
    return arr[idx];
}

int main()
{
    int arr[] = {10, 20, 30};
    try
    {
        cout << "10 / 2 = " << divide(10, 2) << endl;
        cout << "arr[1] = " << getAt(arr, 3, 1) << endl;
        cout << "10 / 0 = " << divide(10, 0) << endl;   // 抛出 DivideByZero
        cout << "arr[9] = " << getAt(arr, 3, 9) << endl; // 不会执行
    }
    catch (const DivideByZero& e) // 派生类在前
    {
        cerr << "[除零错误] " << e.what() << endl;
    }
    catch (const OutOfRange& e)
    {
        cerr << "[越界错误] " << e.what() << endl;
    }
    catch (const exception& e) // 标准异常基类兜底
    {
        cerr << "[其它标准异常] " << e.what() << endl;
    }
    cout << "异常已处理，程序继续运行" << endl;
    return 0;
}
