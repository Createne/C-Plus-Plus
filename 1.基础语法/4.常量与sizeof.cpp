/**
【常量】
定义：初始化后不可再修改的值，常用 const 或 constexpr 定义。
作用：固定不应被修改的数值（如 PI、数组上限），防止误改并提高可读性。
注意事项：
1. 优先用 const / constexpr 而非 #define，后者只是文本替换、无类型也不受作用域约束；
2. const 必须定义时初始化。

【sizeof 运算符】
定义：编译期运算符，返回对象或类型占用的字节数。
作用：查询各数据类型的内存占用，也常用于计算数组元素个数。
注意事项：
1. sizeof 不会执行括号内的表达式；
2. 数组作函数参数会退化为指针，此时 sizeof 得到的只是指针大小，无法求出元素个数。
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
