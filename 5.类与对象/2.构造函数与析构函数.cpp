/**
【构造函数】
定义：与类名同名、无返回值，在对象创建时自动调用以完成初始化。
作用：保证对象「生来已初始化」，可重载以提供多种创建方式。
注意事项：
1. 可带参数、可重载，不能声明为 virtual；
2. 未自定义时编译器才会自动生成默认无参构造。

【析构函数】
定义：名为 ~类名、无参数无返回值，在对象销毁前自动调用以清理资源。
作用：保证对象「死前已释放资源」，避免忘记释放导致泄漏。
注意事项：
1. 不可重载；
2. 作为基类时应声明为 virtual，且不要抛异常；
3. 类持有堆资源时应遵循 Rule of Three / Five。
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
