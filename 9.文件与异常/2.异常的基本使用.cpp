#include <iostream>
#include <stdexcept>
using namespace std;

int divide(int a, int b) {
    if (b == 0) throw runtime_error("除数不能为 0");
    return a / b;
}

int main() {
    try {
        cout << divide(10, 2) << endl;
        cout << divide(10, 0) << endl;
    } catch (const exception& e) {     // 捕获标准异常基类
        cout << "捕获异常: " << e.what() << endl;
    }
    return 0;
}
