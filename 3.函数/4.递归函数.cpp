#include <iostream>
using namespace std;

// 递归：函数自己调用自己，必须有明确的终止条件（递归出口）
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int main() {
    for (int i = 1; i <= 5; i++)
        cout << i << "! = " << factorial(i) << endl;
    return 0;
}
