/**
【STL：std::string】
定义：std::string 是标准库提供的字符串类，封装动态字符缓冲区与常用字符串操作。
作用：替代容易缓冲区溢出的 C 风格字符数组，安全方便地处理文本。
注意事项：
1. find 找不到时返回 std::string::npos，不要直接和 -1 比较；
2. c_str() 返回的指针在 string 被修改或销毁后失效；
3. 频繁拼接前可 reserve() 减少重新分配；
4. cin >> s 遇空格截断，读整行用 getline。
*/
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

int main()
{
    string s = "hello";
    s.reserve(64); // 预留容量，减少多次拼接导致的重新分配
    s += " world";
    cout << "拼接结果：" << s << "，长度：" << s.size() << endl;

    // 查找：必须和 npos 比较
    size_t pos = s.find("world");
    cout << "find(\"world\") = " << pos << "，找到？" << (pos != string::npos ? "是" : "否") << endl;
    cout << "find(\"C++\") 找到？" << (s.find("C++") != string::npos ? "是" : "否") << endl;

    // 子串、替换、比较
    cout << "子串(0, 5)：" << s.substr(0, 5) << endl;
    s.replace(6, 5, "C++");
    cout << "替换后：" << s << "，与 \"hello C++\" 相等？" << (s == "hello C++" ? "是" : "否") << endl;

    // getline 可以读取含空格的整行（这里用字符串流模拟输入，避免交互）
    istringstream iss("one two three");
    string line;
    getline(iss, line);
    cout << "getline 整行读取：" << line << endl;

    return 0;
}
