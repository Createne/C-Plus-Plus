/**
【多态与虚函数】
定义：多态指同一调用形式作用于不同对象时表现出不同行为；基类函数加 virtual 即为虚函数。
作用：编写与具体类型解耦的通用代码，新增派生类时无需修改调用方逻辑。
注意事项：只有通过基类指针或引用调用虚函数才触发动态绑定，按值传参会对象切片而退化为基类行为；派生类重写建议加 override，让签名写错在编译期暴露；基类析构应声明为 virtual；
    构造函数不能是虚函数。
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
