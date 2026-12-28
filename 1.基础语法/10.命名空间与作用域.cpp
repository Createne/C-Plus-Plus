/**
命名空间与作用域

1. 命名空间：给名字分组，避免重名。
   Math::value 与 Physics::value 可以同名，用「命名空间名::名字」访问。

2. std 与 using：
   std 是标准库命名空间，cout、cin、string 全名是 std::cout、std::cin、std::string。
   三种写法：
       std::cout;                  每次写全名，最安全
       using std::cout;            按需引入，写在 #include 下面，一行一个
       using namespace std;        引入全部，学习省事；头文件里不要写，容易重名

3. 名字遮蔽：函数内的 value 会挡住全局 value，写 ::value 取全局的那个。

4. :: 的用法（作用域解析运算符）：
   命名空间::名字     Math::add、std::cout
   类名::静态成员      MyClass::create()
   ::名字             全局名字，如 ::value
   对象的方法用 .（obj.f()），指针用 ->（p->f()），不用 ::。
*/
#include <iostream>
using namespace std; // 本例为省事引入整个 std；实际项目建议按需引入

int value = 100; // 全局变量

// 两个命名空间各有一套同名 value / add
namespace Math
{
    int value = 10;

    int add(int a, int b)
    {
        return a + b;
    }
}

namespace Physics
{
    int value = 20;

    int add(int a, int b)
    {
        return a + b + 1; // 故意与 Math::add 不同，便于区分
    }
}

void showScope()
{
    int value = 5; // 局部变量，遮蔽全局 value
    cout << "块内局部 value = " << value << endl;
    cout << "全局 value = " << ::value << endl; // :: 表示全局

    static int counter = 0;
    ++counter;
    cout << "static counter = " << counter << endl;
}

int main()
{
    cout << "Math::value = " << Math::value << endl;
    cout << "Physics::value = " << Physics::value << endl;
    cout << "Math::add(2, 3) = " << Math::add(2, 3) << endl;
    cout << "Physics::add(2, 3) = " << Physics::add(2, 3) << endl;

    showScope();
    showScope();

    return 0;
}
