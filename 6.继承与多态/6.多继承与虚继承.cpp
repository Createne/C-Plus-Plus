/**
【多继承与虚继承】
定义：一个派生类可同时继承多个基类；虚继承（virtual public）让多条继承路径共享同一个基类子对象。
作用：组合多个基类的能力；用虚继承解决菱形继承中「基类被复制多份、访问同名成员产生二义性」的问题。
注意事项：菱形继承如果不加 virtual，Derived 中会有两份 Base 成员，访问必须加作用域限定；
          虚继承由最底层派生类负责初始化虚基类，构造顺序中虚基类优先于所有非虚基类。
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
