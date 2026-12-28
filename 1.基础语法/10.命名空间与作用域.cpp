/**
命名空间与作用域

1. 命名空间：给名字分组，避免重名。
   Math::value 与 Physics::value 可以同名，用「命名空间名::名字」访问。
   :: 是作用域解析运算符。

2. std 与 using namespace std;
   std 是标准库的命名空间，cout、cin、string 的全名是 std::cout、std::cin、std::string。
   using namespace std; 把 std 的名字引入当前作用域，之后可直接写 cout，不用写 std::cout。
   学习、单文件可以用；头文件里不要写，容易重名。
   更稳妥的做法是按需引入（写在 #include 下面，每个名字一行）：
       using std::cout;
       using std::cin;
   或者直接每次写 std::cout。

3. 名字遮蔽：函数内的 value 会挡住全局 value，写 ::value 才能取到全局的那个。

4. static 局部变量：只在第一次调用时初始化，函数结束后值仍保留，
   所以两次调用 showScope() 会看到 counter 从 1 变到 2。
   全局变量默认为 0，普通局部变量不初始化则是随机值。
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

    static int counter = 0; // 只初始化一次，函数结束后值保留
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
    showScope(); // 再次调用，观察 counter 累加

    return 0;
}
