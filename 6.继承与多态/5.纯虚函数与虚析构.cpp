/**
【纯虚函数与抽象类】
定义：形如「virtual 返回类型 函数名() = 0;」的声明为纯虚函数，含纯虚函数的类是抽象类。
作用：定义只描述接口、不提供具体实现的抽象基类，强制派生类遵守统一契约。
注意事项：
1. 抽象类不能实例化，但可以声明它的指针与引用；
2. 派生类必须实现全部纯虚函数才能创建对象，否则仍是抽象类。

【虚析构函数】
定义：基类中声明为 virtual 的析构函数，如 virtual ~Base() = default;。
作用：保证通过基类指针 delete 派生对象时，先析构派生部分再析构基类部分。
注意事项：
1. 虚析构函数要有函数体（哪怕写 = default），只声明不定义会导致链接错误；
2. 可能被继承或经基类指针释放的类都应声明虚析构。
*/

#include <iostream>
using namespace std;

class Shape                          // 抽象类：不能实例化
{
public:
    virtual double area() const = 0; // 纯虚函数：派生类必须实现
    virtual ~Shape() = default;
};

class Circle : public Shape
{
public:
    explicit Circle(double r)
        : m_R(r)
    {
    }

    double area() const override
    {
        return 3.14 * m_R * m_R;
    }

private:
    double m_R;
};

int main()
{
    Shape* s = new Circle(2.0);   // 基类指针指向派生对象
    cout << "面积: " << s->area() << endl;
    delete s;                     // 虚析构确保派生类资源被正确释放

    return 0;
}
