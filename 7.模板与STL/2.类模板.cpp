/**
 * 【类模板】
 * 定义：类模板是带类型参数的类定义，实例化时必须显式指定具体类型，如 Box<int>。
 * 原理：编译器按指定类型生成对应的类版本，成员变量与成员函数都使用该类型；
 *       与函数模板不同，类模板不能从构造实参自动推导类型参数。
 * 作用：实现与元素类型无关的通用容器与数据结构，如 std::vector<T>、std::pair<T1, T2>。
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
