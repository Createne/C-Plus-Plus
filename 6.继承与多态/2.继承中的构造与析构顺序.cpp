/**
 * 【继承中的构造与析构顺序】
 * 定义：创建派生类对象时先构造基类部分再构造派生类部分，销毁时顺序相反。
 * 原理：派生类构造函数可在初始化列表中调用基类构造函数（不写则调用基类默认构造）；
 *       析构时先执行派生类析构函数清理自身资源，再自动调用基类析构函数。
 * 作用：保证基类成员在派生类使用前已完成初始化，且派生类先于基类被清理。
 */

#include <iostream>
using namespace std;

class Base
{
public:
    Base()
    {
        cout << "Base 构造" << endl;
    }

    ~Base()
    {
        cout << "Base 析构" << endl;
    }
};

class Derived : public Base
{
public:
    Derived()
    {
        cout << "Derived 构造" << endl;
    }

    ~Derived()
    {
        cout << "Derived 析构" << endl;
    }
};

int main()
{
    Derived d;    // 先构造基类、再构造派生类；析构顺序相反
    return 0;
}
