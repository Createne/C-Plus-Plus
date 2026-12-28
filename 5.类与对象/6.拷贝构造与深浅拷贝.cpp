/**
【拷贝构造与深浅拷贝】
定义：拷贝构造用同类已有对象构造新对象；浅拷贝只复制指针值，深拷贝另申请内存并复制内容。
作用：正确管理含动态资源的类，防止重复 delete 与悬垂指针。
注意事项：类持有堆资源时必须同时自定义析构、拷贝构造与拷贝赋值（Rule of Three）；浅拷贝使两个对象指向同一内存，析构时二次释放会崩溃；
    拷贝构造参数必须写成 const 类名&，按值传递会无限递归。
*/

#include <iostream>
using namespace std;

class Person
{
public:
    Person(int age, int height)
        : m_Age(age), m_Height(new int(height))
    {
    }

    // 深拷贝：自己申请新内存，避免两个对象析构时释放同一块堆内存
    Person(const Person& p)
        : m_Age(p.m_Age), m_Height(new int(*p.m_Height))
    {
    }

    ~Person()
    {
        delete m_Height;
    }

    int height() const
    {
        return *m_Height;
    }

private:
    int m_Age;
    int* m_Height;
};

int main()
{
    Person p1(18, 175);
    Person p2(p1);      // 调用拷贝构造函数（深拷贝）
    cout << "p1 身高: " << p1.height() << ", p2 身高: " << p2.height() << endl;

    return 0;
}
