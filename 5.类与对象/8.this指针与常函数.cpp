/**
 * 【this 指针与常函数】
 * 定义：this 是指向当前对象自身的隐含指针；const 成员函数承诺不修改对象的数据成员。
 * 原理：非静态成员函数内部都有 this，可用 this->成员区分同名形参与成员变量；
 *       return *this 返回对象自身引用以支持链式调用；const 加在参数表后使 this 指向 const 对象。
 * 作用：解决命名冲突、实现链式接口，并通过 const 表明函数无修改副作用。
 */

#include <iostream>
using namespace std;

class Person
{
public:
    Person(int age)
        : m_Age(age)
    {
    }

    // this 指向调用该函数的对象本身，用来区分同名形参和成员变量
    Person& addAge(int n)
    {
        this->m_Age += n;
        return *this;
    }

    // const 成员函数：承诺不修改对象成员
    void show() const
    {
        cout << "年龄: " << m_Age << endl;
    }

private:
    int m_Age;
};

int main()
{
    Person p(18);
    p.addAge(2).addAge(3);   // 链式调用
    p.show();

    return 0;
}
