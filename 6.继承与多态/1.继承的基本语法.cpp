/**
【继承的基本语法】
定义：继承允许新类（派生类）复用已有类（基类）的成员，语法为 class 派生类 : 继承方式 基类。
作用：抽取公共属性与行为形成基类，减少重复代码并建立「是一个（is-a）」的类层次。
注意事项：
1. public 继承最常用，能保留基类 public 接口；
2. private / protected 继承会改变外部可见性；
3. 基类 private 成员虽被继承但派生类内不能直接访问；
4. 只为复用代码而滥用继承往往不如用组合。
*/

#include <iostream>
using namespace std;

class Base
{
public:
    int m_A = 10;
protected:                      // 派生类可访问，类外不可访问
    int m_B = 20;
};

class Derived : public Base     // 公有继承
{
public:
    void show()
    {
        cout << m_A + m_B << endl;
    }
};

int main()
{
    Derived d;
    d.show();
    cout << "基类成员: " << d.m_A << endl;

    return 0;
}
