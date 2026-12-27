#include <iostream>
using namespace std;

int main() {
    cout << "for: ";
    for (int i = 1; i <= 5; i++) cout << i << " ";
    cout << endl;

    int n = 3;
    cout << "while: ";
    while (n > 0) cout << n-- << " ";
    cout << endl;

    cout << "break/continue: ";
    for (int i = 1; i <= 6; i++) {
        if (i == 3) continue;   // 跳过本次循环
        if (i == 6) break;      // 结束整个循环
        cout << i << " ";
    }
    cout << endl;
    return 0;
}
