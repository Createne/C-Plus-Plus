#include <iostream>
using namespace std;

class Animal {
public:
    virtual void speak() { cout << "动物叫" << endl; }
    virtual ~Animal() = default;   // 多态基类的析构函数必须为虚函数
};
class Cat : public Animal {
public:
    void speak() override { cout << "喵喵" << endl; }  // 重写虚函数
};
class Dog : public Animal {
public:
    void speak() override { cout << "汪汪" << endl; }
};

void doSpeak(Animal& a) { a.speak(); }  // 基类引用：运行期决定调用哪个版本

int main() {
    Cat cat; Dog dog;
    doSpeak(cat);
    doSpeak(dog);
    return 0;
}
