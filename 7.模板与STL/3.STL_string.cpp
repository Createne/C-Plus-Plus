/**
 * 【STL：std::string】
 * 定义：std::string 是标准库提供的字符串类，封装了动态字符缓冲区与常用字符串操作。
 * 原理：内部自动管理内存，支持拼接（+=）、查找（find）、取子串（substr）等；
 *       find 找不到时返回 std::string::npos，不必手动处理 '\0' 或释放内存。
 * 作用：替代容易缓冲区溢出的 C 风格字符数组，安全方便地处理文本。
 */

#include <iostream>
#include <string>
using namespace std;

int main()
{
    string s = "hello";
    s += " world";                         // 拼接
    cout << s << ", 长度: " << s.size() << endl;
    cout << "查找 world: " << s.find("world") << endl;  // 找不到返回 npos
    cout << "子串(0,5): " << s.substr(0, 5) << endl;

    return 0;
}
