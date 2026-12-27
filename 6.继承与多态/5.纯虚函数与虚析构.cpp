#include <iostream>
using namespace std;

class Shape {                            // 抽象类：不能实例化
public:
    virtual double area() const = 0;     // 纯虚函数：派生类必须实现
    virtual ~Shape() = default;
};
class Circle : public Shape {
public:
    explicit Circle(double r) : m_R(r) {}
    double area() const override { return 3.14 * m_R * m_R; }
private:
    double m_R;
};

int main() {
    Shape* s = new Circle(2.0);   // 基类指针指向派生对象
    cout << "面积: " << s->area() << endl;
    delete s;                     // 虚析构确保派生类资源被正确释放
    return 0;
}
