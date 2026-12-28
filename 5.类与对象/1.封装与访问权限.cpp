/**
【封装】
定义：把数据（成员属性）与操作数据的函数（成员方法）放进类，并控制外部访问。
作用：隐藏实现细节、保护对象状态，修改内部实现时不影响调用者。
注意事项：数据成员一般设为 private，通过 public 的 getter/setter 间接读写，
    并在 setter 中校验合法性，否则封装与校验都形同虚设。

【访问权限】
定义：public / protected / private 规定成员在类内、派生类内与类外的可见性。
作用：明确哪些接口对外开放、哪些仅供内部或派生类使用。
注意事项：class 默认 private，struct 默认 public；
    private 成员被继承但派生类不能直接访问，protected 成员可被派生类访问。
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
