/**
【多态】
定义：同一调用形式作用于不同对象时表现出不同行为，分为静态多态与动态多态。
作用：编写与具体类型解耦的通用代码，新增派生类时无需修改调用方逻辑。
注意事项：
1. 只有通过基类指针或引用调用虚函数才触发动态绑定；
2. 按值传参会对象切片，退化为基类行为。

【虚函数】
定义：基类成员函数前加 virtual，允许派生类用 override 重写并在运行期分派。
作用：让同一句 base->show() 调用到不同派生类的实现。
注意事项：
1. 基类析构应声明为 virtual，否则经基类指针 delete 派生对象时派生部分不会被析构；
2. 构造函数不能是虚函数；
3. 重写时建议加 override 让签名错误在编译期暴露。
*/

#include <iostream>
using namespace std;

class Animal
{
public:
    virtual void speak()
    {
        cout << "动物叫" << endl;
    }

    virtual ~Animal() = default;   // 多态基类的析构函数必须为虚函数
};

class Cat : public Animal
{
public:
    void speak() override
    {
        cout << "喵喵" << endl;
    }
};

class Dog : public Animal
{
public:
    void speak() override
    {
        cout << "汪汪" << endl;
    }
};

void doSpeak(Animal& a)
{
    a.speak();   // 基类引用：运行期决定调用哪个版本
}

int main()
{
    Cat cat;
    Dog dog;
    doSpeak(cat);
    doSpeak(dog);

    return 0;
}
