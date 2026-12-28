/**
【this 指针】
定义：隐含在对象成员函数中的指针，指向调用该函数的对象自身。
作用：区分形参与同名成员、返回当前对象引用以实现链式调用。
注意事项：
1. 只能在非静态成员函数中使用；
2. return *this 返回当前对象引用，不能对临时或已销毁对象调用成员函数后再返回其引用。

【const 成员函数（常函数）】
定义：形参表后加 const 的成员函数，承诺不修改对象状态。
作用：向调用者表明函数无修改副作用，const 对象也只能调用这类函数。
注意事项：
1. 函数内 this 的类型为 const 类名*，不能修改普通成员（mutable 除外）；
2. const 对象调用非 const 成员函数会编译报错。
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
