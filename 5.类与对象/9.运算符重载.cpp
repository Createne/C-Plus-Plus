/**
 * 【运算符重载】
 * 定义：为自定义类型重新定义运算符的行为，使其能像内置类型一样参与运算。
 * 原理：重载本质是具有特殊名字的函数（如 operator+）；作成员函数时左操作数是 this，
 *       而 << 的左操作数是 ostream，只能写成非成员友元函数才能访问 private 成员。
 * 作用：让 p1 + p2、cout << p1 等写法对自定义类自然成立，提升代码可读性。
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

    Person operator+(const Person& other) const
    {
        return Person(m_Age + other.m_Age);
    }

    // 友元函数可访问 private 成员，常用于重载 <<
    friend ostream& operator<<(ostream& os, const Person& p);

private:
    int m_Age;
};

ostream& operator<<(ostream& os, const Person& p)
{
    return os << "年龄:" << p.m_Age;
}

int main()
{
    Person p1(10);
    Person p2(20);
    cout << (p1 + p2) << endl;

    return 0;
}
