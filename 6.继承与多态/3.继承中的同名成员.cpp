/**
【继承中的同名成员】
定义：派生类定义了与基类同名的成员或函数时，派生类版本会隐藏（屏蔽）基类版本。
作用：必要时定制同名行为，同时保留显式调用基类实现的能力。
注意事项：
1. 同名函数隐藏不看参数列表，哪怕签名不同也会屏蔽基类全部同名函数（与重载不同）；
2. 要访问基类版本须显式写「基类::成员」；
3. 想实现运行期多态应使用 virtual + override，而非同名隐藏。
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
