#include <iostream>
using namespace std;

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

// 通过函数指针调用不同函数，常用于回调
int calc(int (*op)(int, int), int a, int b) { return op(a, b); }

int main() {
    int (*fp)(int, int) = add;   // fp 指向 add
    cout << "fp(3, 2) = " << fp(3, 2) << endl;
    cout << "calc(sub) = " << calc(sub, 3, 2) << endl;
    return 0;
}
