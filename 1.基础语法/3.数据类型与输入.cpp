/**
【基本数据类型与标准输入】
定义：数据类型决定变量占多少内存及能做哪些运算；cin 是标准输入流对象。
作用：接收用户的整数、小数、字符、字符串和布尔值，供程序分别处理。
注意事项：cin >> 遇到空白字符即结束当前项；bool 请输 0 或 1（输 true 会读出 0）；string 遇空格截断；
    输入类型不匹配会使流进入错误状态，后续读取全部失效，需 clear() 恢复。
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
