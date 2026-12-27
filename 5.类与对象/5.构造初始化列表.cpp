#include <iostream>
using namespace std;

class Person {
public:
    // 初始化列表：更高效；const 成员、引用成员只能用这种方式初始化
    Person(int age, double height) : m_Age(age), m_Height(height) {
        cout << "构造函数" << endl;
    }
    void show() const { cout << m_Age << " 岁, " << m_Height << " cm" << endl; }
private:
    int m_Age;
    double m_Height;
};

int main() {
    Person p(18, 175.5);
    p.show();
    return 0;
}
