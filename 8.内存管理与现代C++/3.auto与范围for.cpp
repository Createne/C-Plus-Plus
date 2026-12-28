/**
 * 【auto 与范围 for】
 * 定义：auto 让编译器根据初始值自动推导变量类型；范围 for 直接遍历容器中的每个元素。
 * 原理：auto 在编译期推导，没有运行时开销；for (const auto& x : v)
 *       等价于用迭代器从 v.begin() 遍历到 v.end()，const 引用可避免拷贝大元素。
 * 作用：简化冗长的类型名与遍历写法，让代码更聚焦业务逻辑。
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> v = {1, 2, 3, 4};
    auto sum = 0;                       // auto 自动推导类型
    for (const auto& x : v)             // const 引用避免不必要的拷贝
    {
        sum += x;
    }
    cout << "sum = " << sum << endl;

    return 0;
}
