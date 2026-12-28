/**
【auto 类型推导】
定义：让编译器根据初始值自动推导变量类型。
作用：简化冗长的类型名（尤其迭代器），让代码更聚焦业务逻辑。
注意事项：
1. auto 会忽略顶层 const 与引用：要修改元素写 auto&，只读大对象写 const auto&；
2. 不能用于未初始化的变量或函数形参。

【范围 for】
定义：for (元素变量 : 容器) 形式，依次取出容器中的每个元素。
作用：简化遍历写法，不必手动维护下标或迭代器。
注意事项：
1. 不要在循环体内增删容器元素，否则迭代器失效；
2. 要修改元素必须用引用形式 auto&，否则拿到的是副本。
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
