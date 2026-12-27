#include <iostream>
using namespace std;

class Base {                    // 基类
public:
    int m_A = 10;
protected:                      // 派生类可访问，类外不可访问
    int m_B = 20;
};
class Derived : public Base {   // 公有继承
public:
    void show() { cout << m_A + m_B << endl; }
};

int main() {
    Derived d;
    d.show();
    cout << "基类成员: " << d.m_A << endl;
    return 0;
}
