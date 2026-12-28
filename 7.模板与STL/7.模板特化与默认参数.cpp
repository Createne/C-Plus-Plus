/**
【模板特化】
定义：针对特定类型给出与主模板不同的单独实现，分全特化与偏特化。
作用：为通用模板无法高效或无法正确处理的类型（如 const char*）定制版本。
注意事项：
1. 全特化写 template <>，放在主模板之后、首次使用之前，且接口须与主模板一致；
2. 偏特化只适用于类模板，函数模板只能全特化。
【默认模板参数】
定义：在模板参数列表中为参数指定默认类型或默认值，如 template <typename T = int>。
作用：实例化时可省略参数，像函数默认参数一样简化常见写法。
注意事项：
1. 与函数默认参数类似，通常从右往左连续设置；
2. 类模板与函数模板均可使用，函数模板还要结合调用处的实参推导。
*/
#include <iostream>
#include <cstring>
using namespace std;

// 主模板：通用比较
template <typename T>
bool isEqual(const T& a, const T& b)
{
    return a == b;
}
// 全特化：const char* 需按字符串内容比较，而非比较地址
template <>
bool isEqual<const char*>(const char* const& a, const char* const& b)
{
    return strcmp(a, b) == 0;
}

// 带默认模板参数的类模板
template <typename T = int, int Size = 5>
class FixedArray
{
private:
    T data[Size];

public:
    void set(int i, T v)
    {
        if (i >= 0 && i < Size)
        {
            data[i] = v;
        }
    }

    T get(int i) const
    {
        return data[i];
    }

    int size() const { return Size; }
};

int main()
{
    cout << "isEqual(3, 3) = " << isEqual(3, 3) << endl;

    const char* s1 = "hello";
    const char* s2 = "hello";
    cout << "直接比较地址：" << (s1 == s2 ? "相等" : "不等") << endl;
    cout << "特化按内容比较：" << (isEqual(s1, s2) ? "相等" : "不等") << endl;

    FixedArray<> arr; // 使用默认 T=int, Size=5
    arr.set(0, 42);
    cout << "FixedArray 大小 = " << arr.size() << ", arr[0] = " << arr.get(0) << endl;

    return 0;
}
