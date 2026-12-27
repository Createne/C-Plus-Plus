#include <iostream>
using namespace std;

int main() {
    int a = 10, b = 20;
    const int* p1 = &a;   // 常量指针：不能通过 *p1 改值，但可以改指向
    int* const p2 = &a;   // 指针常量：不能改指向，但可以通过 *p2 改值
    // *p1 = 100;         // 错误：不能修改指向的内容
    p1 = &b;              // 正确：可以改指向
    // p2 = &b;           // 错误：不能改指向
    *p2 = 100;            // 正确：可以修改内容
    cout << "a = " << a << ", *p1 = " << *p1 << endl;
    return 0;
}
