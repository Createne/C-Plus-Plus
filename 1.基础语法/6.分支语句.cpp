/**
【分支语句】
定义：根据条件真假选择执行路径的语句，包括 if / else if / else 和 switch。
作用：按分数、菜单选项等条件让程序做出不同响应。
注意事项：
1. switch 每个 case 末尾要写 break，否则会「穿透」到下一个分支；
2. switch 条件只能是整型或枚举，不能是 string / double；
3. 一串 else if 要按从严到宽的顺序排列。
*/

#include <iostream>
using namespace std;

int main()
{
    int score = 85;
    if (score >= 90)
    {
        cout << "优秀" << endl;
    }
    else if (score >= 60)
    {
        cout << "及格" << endl;
    }
    else
    {
        cout << "不及格" << endl;
    }

    int day = 3;
    switch (day)
    {
    // 每个 case 末尾要写 break，否则会穿透到下一个 case
    case 1:
        cout << "周一" << endl;
        break;
    case 2:
        cout << "周二" << endl;
        break;
    case 3:
        cout << "周三" << endl;
        break;
    default:
        cout << "其他" << endl;
        break;
    }

    return 0;
}
