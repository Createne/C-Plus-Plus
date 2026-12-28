/**
【构造函数的分类及调用】
定义：构造函数按参数分为无参（默认）与有参，按类型分为普通构造与拷贝构造。
作用：演示括号法、显式法、隐式转换法三种创建对象方式，以及拷贝构造被触发的时机。
注意事项：无参构造不能写成 Person p();，会被解析为函数声明；Person(p5); 同理；
          显式法里的 Person(10) 是匿名对象，本行结束就立即析构；隐式转换只适用于单参数构造，
          若不想允许隐式转换，应给构造函数加 explicit。
*/
#include <iostream>
using namespace std;

class Person
{
public:
    int age;

    Person() { cout << "无参构造!" << endl; }
    Person(int a) : age(a) { cout << "有参构造!" << endl; }
    Person(const Person& p) : age(p.age) { cout << "拷贝构造!" << endl; }
    ~Person() { cout << "析构函数!" << endl; }
};

int main()
{
    cout << "--- 括号法（最常用）---" << endl;
    Person p1(10);
    // Person p0();  // 错误：这是函数声明，不是创建对象

    cout << "--- 显式法 ---" << endl;
    Person p2 = Person(20); // Person(20) 是匿名对象，本行结束立即析构
    Person p3 = Person(p2); // 调用拷贝构造
    cout << "p2.age = " << p2.age << ", p3.age = " << p3.age << endl;

    cout << "--- 隐式转换法 ---" << endl;
    Person p4 = 30; // 等价于 Person p4 = Person(30);
    Person p5 = p4; // 等价于 Person p5 = Person(p4);
    // Person(p5);  // 错误：被编译器当成函数声明
    cout << "p4.age = " << p4.age << ", p5.age = " << p5.age << endl;

    return 0;
}
