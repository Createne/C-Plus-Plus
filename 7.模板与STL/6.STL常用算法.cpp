/**
 * 【STL 常用算法】
 * 定义：算法是 <algorithm>、<numeric> 中作用于迭代器区间 [begin, end) 的通用函数。
 * 原理：算法不依赖具体容器类型，只通过迭代器访问元素；sort 排序、accumulate 累加、
 *       find 查找，都接收一对迭代器界定处理范围。
 * 作用：把排序、查找、统计等常见操作写成一行，减少手写循环且复用性高。
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

int main()
{
    vector<int> v = {5, 2, 8, 1, 3};
    sort(v.begin(), v.end());                       // 升序排序
    cout << "排序后: ";
    for (int x : v)
    {
        cout << x << " ";
    }
    cout << "\n求和: " << accumulate(v.begin(), v.end(), 0) << endl;
    cout << "找到 8: " << (find(v.begin(), v.end(), 8) != v.end()) << endl;

    return 0;
}
