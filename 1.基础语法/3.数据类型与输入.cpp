/**
【基本数据类型】
定义：数据类型决定变量占多少内存、取值范围以及能做哪些运算。
作用：按需要选择整数、浮点、字符、字符串或布尔类型保存数据。
注意事项：
1. 整数相除会截断小数，需 1.0 * a / b 才得到浮点结果；
2. bool 赋值非零数为 true，输出默认显示 0 / 1。

【标准输入 cin】
定义：cin 是标准输入流对象，配合 >> 从键盘读取数据。
作用：在运行时接收用户的整数、小数、字符、字符串和布尔值。
注意事项：
1. cin >> 遇到空白字符即结束当前项，string 遇空格截断，读整行用 getline；
2. bool 请输 0 或 1（输 true 会读出 0）；
3. 输入类型不匹配会使流进入错误状态，后续读取全部失效，需 clear() 恢复。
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
