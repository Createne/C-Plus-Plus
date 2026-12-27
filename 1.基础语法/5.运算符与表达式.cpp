#include <iostream>
using namespace std;

int main() {
    int a = 10, b = 3;
    cout << "算术: " << a + b << " " << a - b << " " << a * b
         << " " << a / b << " " << a % b << endl;
    cout << "关系: " << (a > b) << " " << (a == b) << endl;
    cout << "逻辑: " << (a > 0 && b > 0) << " " << (a > 20 || b > 0)
         << " " << !(a == b) << endl;

    int n = 5;
    cout << "++n = " << ++n << ", n++ = " << n++ << ", n = " << n << endl;
    cout << "三目: " << (a > b ? a : b) << " 更大" << endl;
    return 0;
}
