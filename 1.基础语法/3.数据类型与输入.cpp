#include <iostream>
#include <string>
using namespace std;

int main() {
    // 每个值单独一行输入；bool 请输 0 或 1，字符串不含空格
    int a;
    cout << "整数："; cin >> a; cout << a << endl;

    double d;
    cout << "小数："; cin >> d; cout << d << endl;

    char ch;
    cout << "字符："; cin >> ch; cout << ch << endl;

    string str;
    cout << "字符串："; cin >> str; cout << str << endl;

    bool flag;
    cout << "布尔(0/1)："; cin >> flag; cout << flag << endl;

    return 0;
}
