/**
 * 【lambda 表达式】
 * 定义：lambda 是就地定义的匿名函数对象，语法为 [捕获列表](参数列表) { 函数体 }。
 * 原理：[x] 按值捕获外部变量、[&] 按引用捕获，捕获的变量成为闭包对象的成员；
 *       它可像普通函数一样传给 std::count_if 等接受可调用对象的算法。
 * 作用：在调用处直接写简短的筛选或比较逻辑，无需另写全局函数或函数对象。
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    vector<int> v = {3, 1, 4, 1, 5};
    int threshold = 2;

    // [threshold] 按值捕获外部变量；[&] 表示按引用捕获
    int cnt = count_if(v.begin(), v.end(),
                       [threshold](int x)
                       {
                           return x > threshold;
                       });
    cout << "大于 " << threshold << " 的元素个数: " << cnt << endl;

    return 0;
}
