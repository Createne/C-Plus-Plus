#include <iostream>
using namespace std;

#define PI 3.14         // 宏常量：无类型，不推荐新代码使用
const int MAX = 100;    // const 常量：有类型，推荐

int main() {
    cout << "PI = " << PI << ", MAX = " << MAX << endl;
    cout << "int: " << sizeof(int) << " 字节" << endl;
    cout << "double: " << sizeof(double) << " 字节" << endl;
    cout << "char: " << sizeof(char) << " 字节" << endl;

    using Age = int;    // 类型别名，比 typedef 更清晰
    Age age = 18;
    cout << "Age = " << age << endl;
    return 0;
}
