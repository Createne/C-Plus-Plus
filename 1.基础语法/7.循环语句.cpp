/**
 * 【循环语句】
 * 定义：在条件成立时重复执行一段代码的语句，常见有 for、while、do-while。
 * 原理：for 把初始化、条件、更新写在一行；while 每轮先判断条件；
 *       continue 跳过本次循环剩余部分，break 直接结束整个循环。
 * 作用：批量处理重复任务，如遍历数字、累加求和、反复读取输入。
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
