/**
【STL：std::map】
定义：std::map 是按键（key）有序存放「键-值」对的关联容器，键不可重复。
作用：按姓名、编号等键快速检索与修改关联数据，并始终保持键有序。
注意事项：
1. map[key] 在键不存在时会自动插入默认值，仅判断存在请用 count() 或 find()；
2. key 本身不可修改；
3. 不需要有序时应选 unordered_map（平均查找更快）；
4. C++17 结构化绑定可直接拆开 pair。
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
