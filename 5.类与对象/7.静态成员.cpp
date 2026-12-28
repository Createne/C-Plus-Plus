/**
 * 【静态成员】
 * 定义：用 static 修饰的类成员属于类本身而非某个对象，被该类的所有对象共享。
 * 原理：静态成员变量在类内声明、类外初始化，程序只分配一份内存；
 *       静态成员函数没有 this 指针，可通过类名或对象访问静态成员。
 * 作用：统计对象数量、保存所有对象共享的数据，或提供与具体实例无关的工具函数。
 */

#include <iostream>
using namespace std;

class Person
{
public:
    static int s_Count;   // 静态成员：属于类，所有对象共享

    Person()
    {
        ++s_Count;
    }

    ~Person()
    {
        --s_Count;
    }

    static void showCount()
    {
        cout << "当前对象数: " << s_Count << endl;
    }
};

int Person::s_Count = 0;  // 类外初始化（分配内存）

int main()
{
    Person::showCount();
    Person p1;
    Person p2;
    Person::showCount();

    return 0;
}
