#include <iostream>
using namespace std;

template <typename T>
T myMax(T a, T b) { return a > b ? a : b; }   // 编译器按实参自动推导 T

int main() {
    cout << myMax(3, 5) << endl;
    cout << myMax(3.5, 1.2) << endl;
    return 0;
}
