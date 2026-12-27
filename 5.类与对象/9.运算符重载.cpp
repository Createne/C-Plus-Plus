#include <iostream>
using namespace std;

class Person {
public:
    Person(int age) : m_Age(age) {}
    Person operator+(const Person& other) const {
        return Person(m_Age + other.m_Age);
    }
    // 友元函数可访问 private 成员，常用于重载 <<
    friend ostream& operator<<(ostream& os, const Person& p);
private:
    int m_Age;
};
ostream& operator<<(ostream& os, const Person& p) {
    return os << "年龄:" << p.m_Age;
}

int main() {
    Person p1(10), p2(20);
    cout << (p1 + p2) << endl;
    return 0;
}
