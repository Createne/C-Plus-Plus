/**
【静态成员】
定义：用 static 修饰的类成员属于类本身而非某个对象，被该类的所有对象共享。
作用：统计对象数量、保存所有对象共享的数据，或提供与具体实例无关的工具函数。
注意事项：
1. 静态成员变量须在类外初始化一次（C++17 起可用 inline static 在类内初始化）；
2. 静态成员函数没有 this 指针，不能直接访问非静态成员；
3. 静态成员同样受 private / public 权限限制。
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
