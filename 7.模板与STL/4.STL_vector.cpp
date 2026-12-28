/**
 * 【STL：std::vector】
 * 定义：std::vector 是标准库的动态数组，元素在内存中连续存放且可自动扩容。
 * 原理：push_back 在尾部追加元素，size 是当前元素个数，capacity 是已分配容量；
 *       扩容时会申请更大的连续空间并迁移原有元素，因此指针/迭代器可能失效。
 * 作用：替代长度固定的原生数组，适合需要动态增减、支持随机访问的场景。
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> v = {3, 1, 4, 1, 5};
    v.push_back(9);

    for (int x : v)
    {
        cout << x << " ";      // 范围 for 遍历
    }
    cout << "\n大小: " << v.size() << ", 容量: " << v.capacity() << endl;

    return 0;
}
