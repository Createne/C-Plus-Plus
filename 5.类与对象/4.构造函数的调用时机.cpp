/**
 * 【构造函数的调用时机】
 * 定义：拷贝构造函数在用已有对象初始化新对象、按值传参、按值返回局部对象时会被自动调用。
 * 原理：按值传参相当于执行「Person p1 = p」；按值返回需要把局部对象复制（或移动）到接收处；
 *       现代编译器常做返回值优化（RVO），可能省略一次拷贝，因此两次地址可能相同。
 * 作用：明确拷贝构造的三种触发场景，并区分它与普通的赋值操作。
 */

#include <iostream>
using namespace std;

class Person
{
public:
    Person()
    {
        cout << "无参构造函数!" << endl;
        mAge = 0;
    }

    Person(int age)
    {
        cout << "有参构造函数!" << endl;
        mAge = age;
    }

    Person(const Person& p)
    {
        cout << "拷贝构造函数!" << endl;
        mAge = p.mAge;
    }

    ~Person()
    {
        cout << "析构函数!" << endl;
    }

public:
    int mAge;
};

// 1. 用一个已创建的对象初始化新对象
void test01()
{
    Person man(100);        // 已创建完毕
    Person newman(man);     // 调用拷贝构造函数
    Person newman2 = man;   // 同样调用拷贝构造函数

    // Person newman3;
    // newman3 = man;       // 这是赋值操作，不是调用拷贝构造
}

// 2. 值传递方式给函数传参，相当于 Person p1 = p
void doWork(Person p1)
{
}

void test02()
{
    Person p;
    doWork(p);
}

// 3. 以值方式返回局部对象
Person doWork2()
{
    Person p1;
    cout << (int*)&p1 << endl;
    return p1;
    // 改为 return Person(p1); 后两次地址通常不同
    // 新版本编译器会做返回值优化，减少拷贝构造调用，所以这里地址可能相同
}

void test03()
{
    Person p = doWork2();
    cout << (int*)&p << endl;
}

int main()
{
    cout << "1" << endl;
    test01();

    cout << "2" << endl;
    test02();

    cout << "3" << endl;
    test03();

    return 0;
}
