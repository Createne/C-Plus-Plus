/**
【继承中的构造与析构顺序】
定义：创建派生类对象时先构造基类部分再构造派生类部分，销毁时顺序严格相反。
作用：保证基类成员在派生类使用前已完成初始化，且派生类先于基类被清理。
注意事项：
1. 基类没有默认构造时，派生类必须在初始化列表中显式调用基类构造函数；
2. 若会通过基类指针 delete 派生对象，基类析构函数必须是 virtual，否则派生部分不会被析构。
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
