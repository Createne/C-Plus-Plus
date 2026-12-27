#include <iostream>
#include <string>
using namespace std;

int main() {
    string s = "hello";
    s += " world";                         // 拼接
    cout << s << ", 长度: " << s.size() << endl;
    cout << "查找 world: " << s.find("world") << endl;  // 找不到返回 npos
    cout << "子串(0,5): " << s.substr(0, 5) << endl;
    return 0;
}
