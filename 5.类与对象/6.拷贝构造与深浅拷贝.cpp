/**
【拷贝构造函数】
定义：用同类已有对象初始化新对象的构造函数，常写为 ClassName(const ClassName&)。
作用：让新对象获得与源对象一致的状态，支持按值传参与按值返回。
注意事项：
1. 参数必须写成 const 引用，按值传递会无限递归；
2. 类持有堆资源时必须同时自定义析构、拷贝构造与拷贝赋值（Rule of Three）。

【浅拷贝与深拷贝】
定义：浅拷贝只复制指针值，两个对象共享同一块内存；深拷贝另申请内存并复制内容。
作用：正确管理含动态资源的类，防止重复 delete 与悬垂指针。
注意事项：
1. 浅拷贝析构时会对同一内存二次释放导致崩溃；
2. 凡持有堆资源的类，拷贝时都应实现深拷贝，或改用智能指针托管。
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
