/**
 * 【运算符与表达式】
 * 定义：运算符是对操作数执行运算的符号，表达式由操作数和运算符组成并产出一个值。
 * 原理：算术、关系、逻辑运算符按优先级求值；前置 ++ 先自增再取值，后置 ++ 先取值再自增；
 *       三目运算符 cond ? a : b 根据条件二选一。
 * 作用：完成数值计算、比较判断与逻辑组合，是流程控制的基础。
 */

#include <iostream>
using namespace std;

int main()
{
    int a = 10;
    int b = 3;

    cout << "算术: " << a + b << " " << a - b << " " << a * b
         << " " << a / b << " " << a % b << endl;
    cout << "关系: " << (a > b) << " " << (a == b) << endl;
    cout << "逻辑: " << (a > 0 && b > 0) << " " << (a > 20 || b > 0)
         << " " << !(a == b) << endl;

    int n = 5;
    cout << "++n = " << ++n << endl;
    cout << "n++ = " << n++ << endl;
    cout << "n = " << n << endl;
    cout << "三目: " << (a > b ? a : b) << " 更大" << endl;

    return 0;
}
