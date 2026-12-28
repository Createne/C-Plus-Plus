/**
【构造函数与析构函数】
定义：构造函数在对象创建时自动调用完成初始化；析构函数在对象销毁前自动调用清理资源。
作用：保证对象「生来已初始化、死前已释放资源」，避免忘记初始化或资源泄漏。
注意事项：构造函数与类名同名、无返回值、可重载；析构函数名为 ~类名、无参数、不可重载，且作为基类时应声明为 virtual；析构函数不要抛异常；构造函数不能声明为 virtual。
*/

#include <iostream>
using namespace std;

class Person
{
public:
    Person()
    {
        cout << "Person的构造函数调用" << endl;
    }

    ~Person()
    {
        cout << "Person的析构函数调用" << endl;
    }
};

void test01()
{
    Person p;
}

int main()
{
    test01();   // p 离开 test01 时构造与析构都被调用

    Person p;   // 只调用构造函数，在 main 结束时才释放并调用析构函数

    return 0;
}
