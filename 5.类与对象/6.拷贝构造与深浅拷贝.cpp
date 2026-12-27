#include <iostream>
using namespace std;

class Person {
public:
    Person(int age, int height) : m_Age(age), m_Height(new int(height)) {}
    // 深拷贝：自己申请新内存，避免两个对象析构时释放同一块堆内存
    Person(const Person& p) : m_Age(p.m_Age), m_Height(new int(*p.m_Height)) {}
    ~Person() { delete m_Height; }
    int height() const { return *m_Height; }
private:
    int m_Age;
    int* m_Height;
};

int main() {
    Person p1(18, 175);
    Person p2(p1);      // 调用拷贝构造函数（深拷贝）
    cout << "p1 身高: " << p1.height() << ", p2 身高: " << p2.height() << endl;
    return 0;
}
