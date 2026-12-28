/**
 * 【转义字符】
 * 定义：以反斜杠 \ 开头的特殊字符序列，用来表示无法直接键入或有特殊含义的字符。
 * 原理：编译器在编译字符串字面量时，把 \n、\t、\\ 等序列替换为对应的控制字符或字面字符。
 * 作用：控制换行与对齐输出，并输出引号、反斜杠等本身具有语法含义的字符。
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
