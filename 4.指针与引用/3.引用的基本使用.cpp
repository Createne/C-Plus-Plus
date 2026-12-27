#include <iostream>
using namespace std;

int main() {
    int a = 10;
    int& ref = a;        // 引用是别名：必须初始化，且不能改绑到别的变量
    ref = 20;            // 改 ref 就是改 a
    cout << "a = " << a << ", ref = " << ref
         << ", 地址相同: " << (&a == &ref) << endl;
    // int& r2;          // 错误：引用必须初始化
    const int& cr = 30;  // const 引用可以绑定临时值
    cout << "cr = " << cr << endl;
    return 0;
}
