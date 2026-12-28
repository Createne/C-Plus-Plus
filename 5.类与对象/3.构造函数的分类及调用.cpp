/**
 * 【构造函数的分类及调用】
 * 定义：构造函数按参数分为无参（默认）与有参，按类型分为普通构造与拷贝构造。
 * 原理：创建对象时编译器按实参匹配对应构造函数；括号法最直接，显式法会产生临时匿名对象，
 *       隐式转换法允许「类名 对象 = 值」；无参构造不能加括号，否则会被解析为函数声明。
 * 作用：灵活采用不同方式初始化对象，并理解拷贝构造何时被触发。
 */

#include <iostream>
using namespace std;

// 构造函数分类：按参数分为有参/无参，按类型分为普通构造/拷贝构造
class Person
{
public:
    Person()
    {
        cout << "无参构造函数!" << endl;
    }

    Person(int a)
    {
        age = a;
        cout << "有参构造函数!" << endl;
    }

    Person(const Person& p)
    {
        age = p.age;
        cout << "拷贝构造函数!" << endl;
    }

    ~Person()
    {
        cout << "析构函数!" << endl;
    }

public:
    int age;
};

// 调用无参构造函数
void test01()
{
    Person p;   // 调用无参构造函数
}

// 调用有参构造函数
void test02()
{
    // 2.1 括号法，最常用
    Person p1(10);
    // 注意1：调用无参构造不能加括号，Person p2(); 会被编译器当成函数声明

    // 2.2 显式法
    Person p2 = Person(10);  // Person(10) 单独写是匿名对象，本行结束立即析构
    Person p3 = Person(p2);  // 调用拷贝构造函数
    cout << "p2.age=" << p2.age << endl;

    // 2.3 隐式转换法
    Person p4 = 10;          // 等价于 Person p4 = Person(10);
    Person p5 = p4;          // 等价于 Person p5 = Person(p4);
    // 注意2：Person(p5); 会被编译器当成函数声明，不能用于初始化匿名对象
}

int main()
{
    cout << "test01" << endl;
    test01();

    cout << "test02" << endl;
    test02();

    return 0;
}
