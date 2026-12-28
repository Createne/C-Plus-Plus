/**
【循环语句】
定义：在条件成立时重复执行一段代码的语句，常见有 for、while、do-while。
作用：批量处理重复任务，如遍历数字、累加求和、反复读取输入。
注意事项：
1. continue 只跳过本次循环，break 结束整个循环；
2. 循环条件必须能趋近于假，否则死循环；
3. do-while 至少执行一次；
4. 用 cin 控制循环时，输入类型错误容易让循环卡死。
*/

#include <iostream>
using namespace std;

int main()
{
    cout << "for: ";
    for (int i = 1; i <= 5; i++)
    {
        cout << i << " ";
    }
    cout << endl;

    int n = 3;
    cout << "while: ";
    while (n > 0)
    {
        cout << n-- << " ";
    }
    cout << endl;

    cout << "break/continue: ";
    for (int i = 1; i <= 6; i++)
    {
        if (i == 3)
        {
            continue;   // 跳过本次循环
        }
        if (i == 6)
        {
            break;      // 结束整个循环
        }
        cout << i << " ";
    }
    cout << endl;

    return 0;
}
