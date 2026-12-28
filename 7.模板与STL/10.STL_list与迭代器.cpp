/**
【STL：list 与迭代器】
定义：std::list 是基于双向链表的序列容器；迭代器是类似指针的对象，用来统一遍历各种容器。
作用：list 适合频繁在中间插入/删除；迭代器让算法与容器解耦，begin() 指向首元素、end() 指向末尾之后。
注意事项：list 不支持下标 [] 随机访问，按位置访问需遍历到该节点，时间复杂度 O(n)；
          list 插入/删除不会使其他元素的迭代器失效（被删节点的迭代器除外），而 vector 扩容会使全部迭代器失效；
          end() 是哨兵位置，不可解引用；遍历时删除元素要用 it = lst.erase(it) 接收新迭代器。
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
