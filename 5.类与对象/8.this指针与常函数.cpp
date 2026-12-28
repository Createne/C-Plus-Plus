/**
【this 指针与常函数】
定义：this 是指向当前对象自身的隐含指针；const 成员函数（形参表后加 const）承诺不修改对象数据。
作用：解决形参与成员同名冲突、实现链式接口，并通过 const 表明函数无修改副作用。
注意事项：this 只能在非静态成员函数中使用；const 成员函数内 this 的类型为 const 类名*，不能修改普通成员（mutable 除外）；
    return *this 返回的是当前对象引用，不能用于临时或已销毁对象。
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
