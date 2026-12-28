/**
【多继承】
定义：一个派生类可同时继承多个基类，如 class D : public A, public B。
作用：组合多个基类的属性与能力。
注意事项：
1. 多个基类有同名成员时访问会产生二义性，需用「类名::成员」显式限定；
2. 只为复用代码时可考虑用组合替代多继承。

【虚继承】
定义：在继承方式前加 virtual（如 virtual public Base），让多条继承路径共享同一基类子对象。
作用：解决菱形继承中「公共基类被复制多份、访问同名成员产生二义性」的问题。
注意事项：
1. 虚基类由最底层派生类负责初始化；
2. 构造顺序中虚基类优先于所有非虚基类，且只构造一次。
*/
#include <iostream>
using namespace std;

class Person
{
public:
    int id = 1;
    Person() { cout << "Person()" << endl; }
};

// 虚继承：两条路径共享同一份 Person 子对象
class Student : virtual public Person
{
public:
    int studentNo = 100;
};

class Teacher : virtual public Person
{
public:
    int teacherNo = 200;
};

class TeachingAssistant : public Student, public Teacher
{
public:
    void show()
    {
        cout << "id = " << id // 只有一份，无需写 Student:: 或 Teacher::
             << ", studentNo = " << studentNo
             << ", teacherNo = " << teacherNo << endl;
    }
};

int main()
{
    TeachingAssistant ta;
    ta.id = 42;
    ta.show();

    cout << "Person 子对象只有一份，地址：" << static_cast<Person*>(&ta) << endl;
    return 0;
}
