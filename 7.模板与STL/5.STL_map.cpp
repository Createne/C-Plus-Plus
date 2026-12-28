/**
 * 【STL：std::map】
 * 定义：std::map 是按键（key）有序存放「键-值」对的关联容器，键不可重复。
 * 原理：底层通常是红黑树，插入与查找的时间复杂度为 O(log n)；
 *       map[key] 可插入或读取对应值，count(key) 判断键是否存在；
 *       C++17 结构化绑定可把 pair 直接拆成两个变量。
 * 作用：按姓名、编号等键快速检索和修改关联数据，并始终保持键有序。
 */

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main()
{
    map<string, int> score = {{"张三", 90}, {"李四", 85}};
    score["王五"] = 95;                    // 插入或修改

    // C++17 结构化绑定，按 key 有序输出
    for (const auto& [name, val] : score)
    {
        cout << name << ": " << val << endl;
    }
    cout << "张三: " << (score.count("张三") ? score["张三"] : -1) << endl;

    return 0;
}
