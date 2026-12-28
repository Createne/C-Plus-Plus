/**
【auto 与范围 for】
定义：auto 让编译器根据初始值自动推导变量类型；范围 for 直接遍历容器中的每个元素。
作用：简化冗长的类型名与遍历写法，让代码更聚焦业务逻辑。
注意事项：auto 会忽略顶层 const 与引用：要修改元素写 auto&，只读大对象写 const auto& 避免拷贝；不要在范围 for 内增删容器元素，否则迭代器失效；
    auto 不能用于未初始化的变量或函数形参。
*/
#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;

int main()
{
    // auto 在编译期由初始值推导类型
    auto n = 42;
    auto price = 9.9;
    auto label = string("C++");
    cout << "n = " << n << ", price = " << price << ", label = " << label << endl;

    vector<int> v = {1, 2, 3, 4};

    // const auto&：只读遍历，避免拷贝大元素
    int sum = 0;
    for (const auto& x : v)
    {
        sum += x;
    }
    cout << "sum = " << sum << endl;

    // auto&：直接修改容器中的元素
    for (auto& x : v)
    {
        x *= 2;
    }
    cout << "翻倍后：";
    for (int x : v)
    {
        cout << x << " ";
    }
    cout << endl;

    // 遍历 map 时 auto 推导为 pair<const string, int>
    map<string, int> scores = {{"张三", 90}, {"李四", 85}};
    for (const auto& [name, score] : scores)
    {
        cout << name << "：" << score << endl;
    }

    return 0;
}
