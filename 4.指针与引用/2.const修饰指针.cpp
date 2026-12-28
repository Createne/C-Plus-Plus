/**
【const 修饰指针】
定义：const 可限制指针指向的内容（const int*）或指针本身的指向（int* const）。
作用：在编译期约束数据或指向不被误改，是编写安全接口的常用手段。
注意事项：const 在 * 左侧锁「内容」，在 * 右侧锁「指向」，两侧都加则都不可改；const int* 可指向普通 int，但不能通过它修改该 int；
    指针常量 int* const p 必须在定义时立即初始化。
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
