#include <iostream>
using namespace std;

class Person {
public:
    Person(int age) : m_Age(age) {}
    // this 指向调用该函数的对象本身，常用来区分同名形参和成员变量
    Person& addAge(int n) { this->m_Age += n; return *this; }
    // const 成员函数：承诺不修改对象成员
    void show() const { cout << "年龄: " << m_Age << endl; }
private:
    int m_Age;
};

int main() {
    Person p(18);
    p.addAge(2).addAge(3);   // 链式调用
    p.show();
    return 0;
}
