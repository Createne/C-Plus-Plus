/**
 * 【封装与访问权限】
 * 定义：封装是把数据（成员属性）与操作数据的函数（成员方法）放进类，并控制外部访问权限。
 * 原理：private 成员只能被类内函数访问，public 成员类外可直接访问；
 *       通过 public 的 getter/setter 间接读写私有成员，可在 setter 中校验合法性。
 * 作用：隐藏实现细节、保护对象状态不被随意破坏，修改内部实现时不影响调用者。
 */

#include <iostream>
using namespace std;

class Person
{
private:                // 外部不可直接访问，通过成员函数保护数据
    int m_Age = 0;

public:
    void setAge(int age)
    {
        if (age >= 0 && age <= 150)
        {
            m_Age = age;  // 在 setter 中做合法性检查
        }
    }

    int getAge() const
    {
        return m_Age;
    }
};

int main()
{
    Person p;
    p.setAge(18);
    cout << "年龄: " << p.getAge() << endl;

    // p.m_Age = -10;    // 错误：private 成员类外不可访问
    return 0;
}
