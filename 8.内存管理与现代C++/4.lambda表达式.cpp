/**
【lambda 表达式】
定义：lambda 是就地定义的匿名函数对象，语法为 [捕获列表](参数列表) { 函数体 }。
作用：在调用处直接写简短的筛选或比较逻辑，无需另写全局函数或函数对象。
注意事项：
1. [&] 按引用捕获，若 lambda 被保存并在被捕获变量销毁后执行，会产生悬空引用；
2. 捕获 this 时同样要注意对象生命周期；
3. 按值捕获的变量默认不可修改，需加 mutable；
4. 临时使用可用 auto 保存，不一定要 std::function。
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
