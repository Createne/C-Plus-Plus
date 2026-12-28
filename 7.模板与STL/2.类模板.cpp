/**
【类模板】
定义：类模板是带类型参数的类定义，实例化时必须显式指定具体类型，如 Box<int>。
作用：实现与元素类型无关的通用容器与数据结构，如 std::vector<T>、std::pair<T1, T2>。
注意事项：
1. 类模板一般不能从构造实参推导类型参数（C++17 的 CTAD 除外）；
2. 模板成员函数只在被调用时才实例化，未用到的方法写错也可能不被发现；
3. 模板实现通常放在头文件；
4. 非类型模板参数必须是编译期常量。
*/

#include <iostream>
using namespace std;

template <typename T>
class Box
{
public:
    explicit Box(T v)
        : m_Value(v)
    {
    }

    T get() const
    {
        return m_Value;
    }

private:
    T m_Value;
};

int main()
{
    Box<int> ib(42);          // 类模板必须显式指定类型
    Box<double> db(3.14);
    cout << ib.get() << " " << db.get() << endl;

    return 0;
}
