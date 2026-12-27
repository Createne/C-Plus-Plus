#include <iostream>
using namespace std;

// 同名函数：参数个数或类型不同即可重载；仅返回值不同不能重载
int add(int a, int b) { return a + b; }
double add(double a, double b) { return a + b; }
int add(int a, int b, int c) { return a + b + c; }

int main() {
    cout << add(1, 2) << endl;
    cout << add(1.5, 2.5) << endl;
    cout << add(1, 2, 3) << endl;
    return 0;
}
