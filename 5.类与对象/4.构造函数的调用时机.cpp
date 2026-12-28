/**
【构造函数的调用时机】
定义：拷贝构造在用已有对象初始化新对象、按值传参、按值返回局部对象时会被自动调用。
作用：通过构造/析构打印观察三种触发场景，并区分「拷贝构造」与「普通赋值」。
注意事项：已存在对象之间的 p3 = p 是赋值运算，不会调用拷贝构造；
          现代编译器会做返回值优化（RVO/NRVO），按值返回时可能省略一次拷贝，因此打印的构造次数与地址
          会随编译选项变化；观察地址应用 const void*，用 int* 强转会在 64 位下截断地址。
*/
#include <iostream>
using namespace std;

class Person
{
public:
    int mAge;

    Person() : mAge(0) { cout << "  无参构造" << endl; }
    Person(int age) : mAge(age) { cout << "  有参构造" << endl; }
    Person(const Person& p) : mAge(p.mAge) { cout << "  拷贝构造" << endl; }
    Person& operator=(const Person& p)
    {
        mAge = p.mAge;
        cout << "  赋值运算" << endl;
        return *this;
    }
    ~Person() { cout << "  析构函数" << endl; }
};

// 场景 2：按值传参，相当于执行 Person p1 = p
void doWork(Person p1)
{
    cout << "  进入 doWork，p1.mAge = " << p1.mAge << endl;
}

// 场景 3：按值返回局部对象
Person createPerson()
{
    Person p1(30);
    cout << "  局部对象地址：" << static_cast<const void*>(&p1) << endl;
    return p1;
}

int main()
{
    cout << "--- 1. 用已有对象初始化新对象 ---" << endl;
    Person man(100);
    Person newman(man);   // 调用拷贝构造
    Person newman2 = man; // 同样调用拷贝构造
    Person assigned;
    assigned = man;       // 赋值操作，不调用拷贝构造

    cout << "--- 2. 按值传参 ---" << endl;
    doWork(man);

    cout << "--- 3. 按值返回局部对象（可能被 RVO 优化）---" << endl;
    Person p = createPerson();
    cout << "  接收对象地址：" << static_cast<const void*>(&p) << endl;

    return 0;
}
