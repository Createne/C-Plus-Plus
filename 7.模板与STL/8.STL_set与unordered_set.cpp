/**
【STL：set 与 unordered_set】
定义：set 是按键自动排序且元素唯一的关联容器；unordered_set 基于哈希表，不保证顺序但查找更快。
作用：去重、快速判断「某元素是否存在」，如已读学号集合、敏感词过滤。
注意事项：set 的元素插入后不可修改（改动会破坏树结构），只能删除后重插；
          unordered_set 平均查找 O(1)，最坏可能退化，且不支持按范围有序遍历；
          两者元素都不可重复，要允许重复请用 multiset / unordered_multiset。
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
