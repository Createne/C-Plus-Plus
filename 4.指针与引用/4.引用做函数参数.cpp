#include <iostream>
using namespace std;

void swapByValue(int a, int b) { int t = a; a = b; b = t; }
void swapByRef(int& a, int& b) { int t = a; a = b; b = t; }

int main() {
    int x = 10, y = 20;
    swapByValue(x, y);
    cout << "值传递后: x = " << x << ", y = " << y << endl;
    swapByRef(x, y);
    cout << "引用传递后: x = " << x << ", y = " << y << endl;
    return 0;
}
