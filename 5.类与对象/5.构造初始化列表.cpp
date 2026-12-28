/**
【构造初始化列表】
定义：初始化列表写在构造函数形参后、函数体前，用「成员(初值)」形式直接初始化成员。
作用：提高初始化效率，并且是初始化 const 成员与引用成员的唯一方式。
注意事项：
1. 成员真正初始化的顺序由类中声明顺序决定，与初始化列表的书写顺序无关，写反会导致依赖尚未初始化的成员；
2. const 与引用成员必须用初始化列表，不能用函数体赋值。
*/

#include <iostream>
using namespace std;

class Person
{
public:
    // 初始化列表：更高效；const 成员、引用成员只能用这种方式初始化
    Person(int age, double height)
        : m_Age(age), m_Height(height)
    {
        cout << "构造函数" << endl;
    }

    void show() const
    {
        cout << m_Age << " 岁, " << m_Height << " cm" << endl;
    }

private:
    int m_Age;
    double m_Height;
};

int main()
{
    Person p(18, 175.5);
    p.show();

    return 0;
}
