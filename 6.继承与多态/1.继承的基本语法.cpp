/**
 * 【继承的基本语法】
 * 定义：继承允许新类（派生类）复用已有类（基类）的成员，语法为 class 派生类 : 权限 基类。
 * 原理：public 继承下，基类 public 成员在派生类仍是 public，protected 成员仍是 protected，
 *       private 成员虽被继承但类外和派生类内都不能直接访问。
 * 作用：抽取公共属性与行为形成基类，减少重复代码并建立「是一个（is-a）」的类层次。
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
