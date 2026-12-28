/**
 * 【分支语句】
 * 定义：根据条件真假选择执行路径的语句，包括 if / else if / else 和 switch。
 * 原理：if 按顺序测试布尔条件，命中后执行对应分支；switch 用整型表达式匹配 case 标签，
 *       每个 case 末尾需要 break 跳出，否则会继续"穿透"到下一个 case。
 * 作用：让程序按分数、菜单选项等条件做出不同响应。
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
