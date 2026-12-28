/**
【const 修饰指针】
定义：用 const 限定指针可分为常量指针（const int*）和指针常量（int* const）。
原理：const 在 * 左侧限制"指向的内容"不可改，在 * 右侧限制"指针的指向"不可改；
      两侧都加则内容与指向均不可改。
作用：在编译期约束数据或指针不被误改，是编写安全接口的常用手段。
*/

#include <iostream>
using namespace std;

int main()
{
    int a = 10;
    int b = 20;

    const int* p1 = &a;   // 常量指针：不能通过 *p1 改值，但可以改指向
    int* const p2 = &a;   // 指针常量：不能改指向，但可以通过 *p2 改值

    // *p1 = 100;         // 错误：不能修改指向的内容
    p1 = &b;              // 正确：可以改指向

    // p2 = &b;           // 错误：不能改指向
    *p2 = 100;            // 正确：可以修改内容

    cout << "a = " << a << ", *p1 = " << *p1 << endl;

    return 0;
}
