/**
 * 【构造初始化列表】
 * 定义：初始化列表写在构造函数形参后、函数体前，用「成员(初值)」形式直接初始化成员变量。
 * 原理：成员在进入构造函数体之前就已按列表完成构造，比在函数体内赋值少一次默认构造；
 *       const 成员和引用成员无法在函数体中重新赋值，只能用初始化列表。
 * 作用：提高初始化效率，并且是初始化 const / 引用成员的唯一方式。
 */

#include <iostream>
using namespace std;

class Person
{
public:
    // 初始化列表：更高效；const 成员、引用成员只能用这种方式初始化
    Person(int age, double height)
        : m_Age(age), m_Height(height)
    {
        cout << "构造函数" << endl;
    }

    void show() const
    {
        cout << m_Age << " 岁, " << m_Height << " cm" << endl;
    }

private:
    int m_Age;
    double m_Height;
};

int main()
{
    Person p(18, 175.5);
    p.show();

    return 0;
}
