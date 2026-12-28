/**
【STL：std::vector】
定义：std::vector 是标准库的动态数组，元素在内存中连续存放且可自动扩容。
作用：替代长度固定的原生数组，适合需要动态增减且支持随机访问的场景。
注意事项：
1. 扩容会重新分配内存，使此前保存的指针、引用和迭代器全部失效；
2. reserve() 只预留容量，resize() 才改变元素个数；
3. 头部插入/删除为 O(n)，频繁操作宜用 list 或 deque；
4. vector<bool> 是特化实现，行为特殊。
*/
#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> v = {3, 1, 4, 1, 5};
    v.reserve(20); // 预留容量，避免反复扩容导致迭代器失效
    v.push_back(9);
    cout << "尾插后大小：" << v.size() << "，容量：" << v.capacity() << endl;

    cout << "front = " << v.front() << "，back = " << v.back()
         << "，v[2] = " << v[2] << endl;

    // 按下标删除（erase 返回新的有效迭代器）
    v.erase(v.begin() + 1);
    cout << "删除下标 1 后：";
    for (int x : v)
    {
        cout << x << " ";
    }
    cout << endl;

    // resize 改变元素个数：扩大补 0，缩小截断
    v.resize(3);
    cout << "resize(3) 后大小：" << v.size() << "，容量仍为：" << v.capacity() << endl;

    v.clear();
    cout << "clear() 后是否为空：" << (v.empty() ? "是" : "否") << endl;

    return 0;
}
