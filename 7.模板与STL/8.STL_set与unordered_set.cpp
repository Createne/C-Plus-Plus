/**
【std::set】
定义：基于红黑树、按键自动排序且元素唯一的关联容器。
作用：去重、快速判断元素是否存在，并支持按有序顺序遍历。
注意事项：
1. 元素插入后不可修改（会破坏树结构），只能删除后重插；
2. 查找为 O(log n)，需要允许重复元素请用 multiset。

【std::unordered_set】
定义：基于哈希表的集合，元素唯一但不保证顺序。
作用：去重与快速成员判断，平均查找比 set 更快。
注意事项：
1. 平均查找 O(1)，最坏可能退化，不支持按范围有序遍历；
2. 需要允许重复元素请用 unordered_multiset。
*/
#include <iostream>
#include <set>
#include <unordered_set>
using namespace std;

int main()
{
    set<int> ordered = {5, 2, 9, 2}; // 自动升序并去重
    cout << "set 内容（有序）：";
    for (int x : ordered)
    {
        cout << x << " ";
    }
    cout << endl;

    ordered.insert(7);
    cout << "包含 7 ? " << (ordered.count(7) ? "是" : "否") << endl;
    ordered.erase(2);
    cout << "删除 2 后大小 = " << ordered.size() << endl;

    unordered_set<string> words = {"apple", "banana", "apple"};
    cout << "unordered_set 大小（去重后）= " << words.size() << endl;
    words.insert("orange");
    if (words.find("banana") != words.end())
    {
        cout << "找到 banana" << endl;
    }

    // 遍历 unordered_set 的顺序由哈希决定，不保证与插入顺序一致
    cout << "unordered_set 内容：";
    for (const auto& w : words)
    {
        cout << w << " ";
    }
    cout << endl;

    return 0;
}
