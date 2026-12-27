#include <iostream>
using namespace std;

class Person {
public:
    static int s_Count;   // 静态成员：属于类，所有对象共享
    Person() { ++s_Count; }
    ~Person() { --s_Count; }
    static void showCount() { cout << "当前对象数: " << s_Count << endl; }
};
int Person::s_Count = 0;  // 类外初始化（分配内存）

int main() {
    Person::showCount();
    Person p1, p2;
    Person::showCount();
    return 0;
}
