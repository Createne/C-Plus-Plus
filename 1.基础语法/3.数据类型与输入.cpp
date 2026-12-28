/**
 * 【基本数据类型与标准输入】
 * 定义：数据类型决定变量占多少内存及能做什么运算；cin 是标准输入流对象。
 * 原理：cin >> 变量 按目标类型解析输入，遇到空白字符结束当前项的读取；
 *       bool 输入 0/1 对应 false/true，string 遇到空格即停止。
 * 作用：接收用户的整数、小数、字符、字符串和布尔值，供程序分别处理。
 */

#include <iostream>
#include <string>
using namespace std;

int main()
{
    // 每个值单独一行输入；bool 请输 0 或 1，字符串不含空格
    int a;
    cout << "整数：";
    cin >> a;
    cout << a << endl;

    double d;
    cout << "小数：";
    cin >> d;
    cout << d << endl;

    char ch;
    cout << "字符：";
    cin >> ch;
    cout << ch << endl;

    string str;
    cout << "字符串：";
    cin >> str;
    cout << str << endl;

    bool flag;
    cout << "布尔(0/1)：";
    cin >> flag;
    cout << flag << endl;

    return 0;
}
