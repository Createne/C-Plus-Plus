/**
【std::list】
定义：基于双向链表的序列容器，元素在内存中不连续存放。
作用：适合频繁在中间插入或删除元素的场景。
注意事项：
1. 不支持下标 [] 随机访问，按位置访问需遍历到该节点，时间复杂度 O(n)；
2. 插入/删除不会使其他元素的迭代器失效（被删节点的除外）；
3. 排序须用成员函数 sort()。

【迭代器】
定义：行为类似指针的对象，用来统一遍历各种容器，begin() 指向首元素、end() 指向末尾之后。
作用：让 STL 算法与具体容器解耦，一套算法可用于多种容器。
注意事项：
1. end() 是哨兵位置，不可解引用；
2. 遍历时删除元素要用 it = lst.erase(it) 接收新迭代器；
3. vector 扩容会使全部迭代器失效，list 则不会。
*/
#include <iostream>
#include <list>
using namespace std;

int main()
{
    list<int> lst = {10, 20, 30, 40};

    // 用迭代器遍历并删除偶数，注意 erase 返回下一个有效迭代器
    for (auto it = lst.begin(); it != lst.end();)
    {
        if (*it % 2 == 0)
        {
            it = lst.erase(it);
        }
        else
        {
            ++it;
        }
    }

    cout << "删除偶数后：";
    for (auto it = lst.begin(); it != lst.end(); ++it)
    {
        cout << *it << " ";
    }
    cout << endl;

    // 头插、尾插、指定位置插入
    lst.push_front(5);
    lst.push_back(50);
    auto pos = lst.begin();
    ++pos;
    lst.insert(pos, 100);

    cout << "插入后：";
    for (int x : lst)
    {
        cout << x << " ";
    }
    cout << endl;

    return 0;
}
