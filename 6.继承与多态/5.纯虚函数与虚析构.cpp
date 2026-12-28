/**
 * 【纯虚函数与虚析构】
 * 定义：纯虚函数是形如「virtual 返回类型 函数名() = 0;」的声明，含纯虚函数的类是抽象类。
 * 原理：抽象类不能实例化，派生类必须实现全部纯虚函数才能创建对象；
 *       基类指针 delete 派生对象时，虚析构保证先调用派生类析构再调用基类析构。
 * 作用：定义只描述接口、不提供具体实现的抽象基类，强制派生类遵守统一契约。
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
