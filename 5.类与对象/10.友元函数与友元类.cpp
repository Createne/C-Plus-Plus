/**
【友元函数】
定义：用 friend 声明在类内的非成员函数，可访问该类的 private / protected 成员。
作用：实现需要同时访问两个类内部数据的运算符，如 cout << p 的 operator<<。
注意事项：
1. 友元不是成员函数，没有 this 指针；
2. 破坏封装，只在必要时使用；
3. 定义在类内时是隐式 inline。

【友元类】
定义：被另一个类用 friend class 声明后，其所有成员函数都可访问授予方私有成员。
作用：为紧密协作的类（如容器与迭代器）提供高效访问入口。
注意事项：友元关系不是相互的（A 声明 B 为友元，B 不自动是 A 的友元），也不可传递、不可继承。
*/
#include <iostream>
#include <cstdlib>
using namespace std;

class Point
{
private:
    int x, y;

public:
    Point(int x_, int y_) : x(x_), y(y_) {}

    // 声明全局函数为友元，使其能直接读私有成员
    friend ostream& operator<<(ostream& os, const Point& p);

    // 声明整个类为友元
    friend class DistanceCalculator;
};

ostream& operator<<(ostream& os, const Point& p)
{
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}

class DistanceCalculator
{
public:
    // 友元类成员可直接访问 Point 的 private 成员
    static int manhattan(const Point& a, const Point& b)
    {
        return abs(a.x - b.x) + abs(a.y - b.y);
    }
};

int main()
{
    Point p1(1, 2);
    Point p2(4, 6);
    cout << "p1 = " << p1 << ", p2 = " << p2 << endl;
    cout << "曼哈顿距离 = " << DistanceCalculator::manhattan(p1, p2) << endl;

    return 0;
}
