/**
 * 【继承中的同名成员】
 * 定义：派生类定义了与基类同名的成员或函数时，派生类版本会屏蔽（隐藏）基类版本。
 * 原理：名字查找先从派生类作用域开始，命中即停止；要访问被隐藏的基类成员，
 *       需显式加基类作用域限定符「Base::」。这不同于虚函数运行期的覆盖（override）。
 * 作用：必要时定制同名行为，同时保留显式调用基类实现的能力。
 */

#include <iostream>
using namespace std;

class Base
{
public:
    int m_A = 100;
    void func()
    {
        cout << "Base::func" << endl;
    }
};

class Derived : public Base
{
public:
    int m_A = 200;
    void func()
    {
        cout << "Derived::func" << endl;
    }
};

int main()
{
    Derived d;
    cout << d.m_A << endl;         // 默认访问派生类成员（屏蔽基类同名成员）
    cout << d.Base::m_A << endl;   // 加作用域访问基类成员
    d.func();
    d.Base::func();

    return 0;
}
