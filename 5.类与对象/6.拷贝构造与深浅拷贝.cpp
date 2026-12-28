/**
 * 【拷贝构造与深浅拷贝】
 * 定义：拷贝构造用同类已有对象构造新对象；浅拷贝只复制指针值，深拷贝另申请内存并复制内容。
 * 原理：默认拷贝构造逐成员按值复制，若成员是指向堆的指针，两个对象会指向同一块内存，
 *       析构时重复 delete 导致崩溃；自定义拷贝构造用 new 申请独立内存即可避免。
 * 作用：正确管理含动态资源的类，防止重复释放与悬垂指针。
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
