/**
【转义字符】
定义：以反斜杠 \ 开头的特殊字符序列，表示无法直接键入或有特殊含义的字符。
作用：控制换行与对齐输出，输出引号、反斜杠等本身具有语法含义的字符。
注意事项：
1. \n 是换行、\t 是制表、\\ 表示反斜杠本身；
2. 把反斜杠写成斜杠 / 会编译失败；
3. Windows 路径中的 \ 在字符串里要写成 \\，或使用原始字符串 R"(...)"。
*/

#include <iostream>
using namespace std;

int main()
{
    // 换行符 \n
    cout << "helloworld" << endl;
    cout << "helloworld\n";

    // 反斜杠 \\：输出一个反斜杠需要写两个
    cout << "\\" << endl;

    // 水平制表符 \t：对齐到下一个制表位（通常每 8 列）
    cout << "a\thelloworld" << endl;
    cout << "aa\thelloworld" << endl;
    cout << "aaa\thelloworld" << endl;
    cout << "aaaa\thelloworld" << endl;

    return 0;
}
