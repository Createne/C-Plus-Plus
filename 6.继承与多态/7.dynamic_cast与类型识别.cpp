/**
【dynamic_cast 与运行时类型识别】
定义：dynamic_cast 在运行时把基类指针/引用安全地转换为派生类指针/引用；typeid 可查询对象的实际类型。
作用：处理「只有基类指针、但需要调用某个派生类特有函数」的场景，转换失败会返回 nullptr（指针版）而不崩溃。
注意事项：dynamic_cast 要求基类至少有一个虚函数（多态类型），否则编译报错；
          指针转换失败返回 nullptr，引用转换失败抛出 bad_cast 异常，须先判空；
          频繁 dynamic_cast 往往意味着设计可改进，优先考虑把公共行为放进虚函数。
*/
#include <iostream>
#include <typeinfo>
using namespace std;

class Shape
{
public:
    virtual ~Shape() = default; // 多态类型：有虚函数才能 dynamic_cast
    virtual double area() const = 0;
};

class Circle : public Shape
{
private:
    double r;

public:
    Circle(double r) : r(r) {}
    double area() const override { return 3.14159 * r * r; }
    double radius() const { return r; } // 派生类特有接口
};

class Rect : public Shape
{
public:
    double area() const override { return 12.0; }
};

void inspect(Shape* s)
{
    cout << "实际类型：" << typeid(*s).name() << "，面积：" << s->area() << endl;

    Circle* c = dynamic_cast<Circle*>(s);
    if (c != nullptr) // 只有真正是 Circle 时才调用 radius()
    {
        cout << "是圆，半径 = " << c->radius() << endl;
    }
    else
    {
        cout << "不是圆，跳过派生类特有操作" << endl;
    }
}

int main()
{
    Circle circle(3.0);
    Rect rect;
    inspect(&circle);
    inspect(&rect);

    return 0;
}
