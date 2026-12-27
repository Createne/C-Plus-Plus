#include <iostream>
using namespace std;

class Base {
public:
    int m_A = 100;
    void func() { cout << "Base::func" << endl; }
};
class Derived : public Base {
public:
    int m_A = 200;
    void func() { cout << "Derived::func" << endl; }
};

int main() {
    Derived d;
    cout << d.m_A << endl;         // 默认访问派生类成员（屏蔽基类同名成员）
    cout << d.Base::m_A << endl;   // 加作用域访问基类成员
    d.func();
    d.Base::func();
    return 0;
}
