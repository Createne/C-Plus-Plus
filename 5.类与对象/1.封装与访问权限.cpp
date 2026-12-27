#include <iostream>
using namespace std;

class Person {
private:                // 外部不可直接访问，通过成员函数保护数据
    int m_Age = 0;
public:
    void setAge(int age) {
        if (age >= 0 && age <= 150) m_Age = age;  // 在 setter 中做合法性检查
    }
    int getAge() const { return m_Age; }
};

int main() {
    Person p;
    p.setAge(18);
    cout << "年龄: " << p.getAge() << endl;
    // p.m_Age = -10;    // 错误：private 成员类外不可访问
    return 0;
}
