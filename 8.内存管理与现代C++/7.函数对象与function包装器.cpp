/**
【函数对象（仿函数）】
定义：重载了 operator() 的类对象，可像函数一样被调用。
作用：携带状态（如阈值）传给 STL 算法，且作为模板参数通常可被内联，性能较好。
注意事项：
1. 调用签名需与算法要求一致；
2. 与 std::function 相比没有类型擦除开销。
【std::function 包装器】
定义：可保存任意可调用对象（普通函数、lambda、仿函数等）的通用包装器。
作用：统一不同类型可调用对象的类型，便于回调与运行时策略切换。
注意事项：
1. 有类型擦除开销；
2. 空 std::function 调用会抛 bad_function_call，用前可判空；
3. 存入捕获引用的 lambda 时，须确保被捕获变量比该包装器活得更久。
*/
#include <iostream>
#include <functional>
#include <vector>
#include <algorithm>
using namespace std;

// 带状态的函数对象：可自定义判定阈值
class GreaterThan
{
private:
    int threshold;

public:
    GreaterThan(int t) : threshold(t) {}

    bool operator()(int x) const
    {
        return x > threshold;
    }
};

// 双参数仿函数，签名与 function<int(int, int)> 一致
class Multiplier
{
public:
    int operator()(int a, int b) const
    {
        return a * b;
    }
};

int add(int a, int b)
{
    return a + b;
}

int main()
{
    vector<int> nums = {3, 8, 12, 5, 20};
    int count = count_if(nums.begin(), nums.end(), GreaterThan(6));
    cout << "大于 6 的元素个数 = " << count << endl;

    // std::function 统一包装三种可调用对象
    function<int(int, int)> f1 = add;
    function<int(int, int)> f2 = [](int a, int b) { return a - b; };
    function<int(int, int)> f3 = Multiplier();
    function<int(int, int)> emptyFunc; // 默认构造为空

    cout << "普通函数 f1(3, 4) = " << f1(3, 4) << endl;
    cout << "lambda   f2(3, 4) = " << f2(3, 4) << endl;
    cout << "仿函数   f3(3, 4) = " << f3(3, 4) << endl;
    cout << "emptyFunc 是否为空：" << (emptyFunc ? "否" : "是") << endl;

    return 0;
}
