/**
【常量与 sizeof 运算符】
定义：常量是初始化后不可修改的值；sizeof 是编译期运算符，返回对象或类型占的字节数。
作用：固定不应被修改的数值（如 PI、数组上限），并查询各数据类型的内存占用。
注意事项：优先用 const / constexpr 而非 #define，后者只是文本替换、无类型也不受作用域约束；const 必须定义时初始化；
    数组作函数参数会退化为指针，此时 sizeof 得到的只是指针大小。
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
