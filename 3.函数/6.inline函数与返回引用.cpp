/**
【inline 函数】
定义：用 inline 建议编译器把短小的函数体直接展开到调用处。
作用：减少频繁调用小函数时的栈帧与调用开销。
注意事项：
1. inline 只是「建议」，复杂函数或递归函数编译器可能忽略；
2. 定义通常放在头文件中，以便各翻译单元都能展开。

【返回引用】
定义：函数返回对象的别名（如 int&、Student&），而不是副本。
作用：支持 cout << get().name 或链式赋值，也避免返回大对象时的拷贝。
注意事项：
1. 绝不能返回局部变量的引用，函数结束局部变量即销毁，会得到悬空引用；
2. 可返回静态变量、成员或由参数传入的对象。
*/
#include <iostream>
using namespace std;

// 适合 inline：函数体短、调用频繁
inline int square(int x)
{
    return x * x;
}

struct Counter
{
    int value = 0;

    // 返回自身引用，支持 obj.add(1).add(2) 链式调用
    Counter& add(int n)
    {
        value += n;
        return *this;
    }
};

// 正确：返回由调用方传入的对象的引用，生命周期由调用方保证
int& maxRef(int& a, int& b)
{
    return (a > b) ? a : b;
}

// 错误示范（不要模仿）：返回局部变量的引用，函数返回后引用即失效
// int& badRef() { int x = 10; return x; }

int main()
{
    cout << "square(7) = " << square(7) << endl;

    Counter c;
    c.add(1).add(2).add(3);
    cout << "链式累加结果 = " << c.value << endl;

    int x = 4, y = 9;
    maxRef(x, y) = 99; // 通过返回的引用直接修改 y
    cout << "x = " << x << ", y = " << y << endl;

    return 0;
}
