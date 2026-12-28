/**
 * 【常量与 sizeof 运算符】
 * 定义：常量是初始化后不可修改的值；sizeof 是编译期运算符，返回对象或类型占用的字节数。
 * 原理：#define 由预处理器做文本替换、没有类型；const 常量有类型且受作用域约束，更安全；
 *       using 定义类型别名，sizeof 在编译期按当前平台确定各类型的大小。
 * 作用：固定不应被修改的数值（如 PI、MAX），并查询各数据类型的内存占用。
 */

#include <iostream>
using namespace std;

#define PI 3.14           // 宏常量：无类型，不推荐新代码使用
const int MAX = 100;      // const 常量：有类型，推荐

int main()
{
    cout << "PI = " << PI << ", MAX = " << MAX << endl;

    cout << "int: " << sizeof(int) << " 字节" << endl;
    cout << "double: " << sizeof(double) << " 字节" << endl;
    cout << "char: " << sizeof(char) << " 字节" << endl;

    using Age = int;      // 类型别名，比 typedef 更清晰
    Age age = 18;
    cout << "Age = " << age << endl;

    return 0;
}
