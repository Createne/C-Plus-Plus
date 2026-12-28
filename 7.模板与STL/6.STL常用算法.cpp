/**
【STL 常用算法】
定义：算法是 <algorithm>、<numeric> 中作用于迭代器区间 [begin, end) 的通用函数。
作用：把排序、查找、统计等常见操作写成一行，减少手写循环且复用性高。
注意事项：
1. 区间是左闭右开 [begin, end)，不含 end；
2. sort 要求随机访问迭代器（vector / array），list 需用成员函数 sort()；
3. accumulate 要包含 <numeric>；
4. 对未排序区间使用 binary_search 结果不可靠。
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
