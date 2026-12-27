#include <iostream>
using namespace std;

// 默认参数必须从右往左连续设置；声明和定义不能同时给默认值
int add(int a, int b = 10) { return a + b; }

// 占位参数：调用时必须传值，但函数体内用不到
void func(int a, int) { cout << "a = " << a << endl; }

int main() {
    cout << add(5) << " " << add(5, 20) << endl;
    func(1, 2);
    return 0;
}
