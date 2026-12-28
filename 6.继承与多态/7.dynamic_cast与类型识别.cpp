/**
【dynamic_cast】
定义：在运行时把基类指针或引用安全地转换为派生类指针或引用。
作用：只有基类指针、却需调用派生类特有函数时，先安全转换再使用。
注意事项：
1. 要求基类至少有一个虚函数（多态类型），否则编译报错；
2. 指针转换失败返回 nullptr，引用转换失败抛出 bad_cast 异常，须先判空；
3. 频繁 dynamic_cast 往往意味着设计可改进，优先考虑把公共行为放进虚函数。

【typeid 运行时类型识别】
定义：typeid(表达式) 返回描述对象实际类型的 std::type_info 对象。
作用：在运行期查询对象的真实类型，或比较两个表达式的类型是否相同。
注意事项：
1. 只有多态类型的表达式才在运行期检查，否则按静态类型判断；
2. 比较用 == / !=，name() 的输出格式由编译器决定，不宜用于跨编译器解析。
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
