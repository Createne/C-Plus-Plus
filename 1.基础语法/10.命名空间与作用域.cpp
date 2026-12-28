/**
命名空间与作用域

1. 命名空间：给名字分组，避免重名。
   Math::value 与 Physics::value 可以同名，用「命名空间名::名字」访问。

2. std 与 using namespace std;
   std 是标准库的命名空间，cout、cin、string 全名是 std::cout、std::cin、std::string。
   using namespace std; 把 std 的名字引入当前作用域，之后可直接写 cout，不用写 std::cout。

3. 三种引入风格怎么选（写在 #include 之后、main 之前；也可写在函数内只对该函数生效）
    1) 每次写 std::xxx       零污染、最安全，大型项目常用
    2) using std::cout;      按需引入单个名字，折中推荐，每行引入一个：
       using std::cin;       （要直接用 cin、endl、string，就各写一行）
       using std::endl;
       using std::string;
    3) using namespace std;  学习、小练习、单文件省事；头文件里绝对不要写，
                             否则 std 里的名字会被导入每个包含它的文件，容易与别人的名字冲突。
                             例如标准库有 std::count 算法，再定义同名全局 count 就可能产生歧义。
    用 Python 类比最直观（std 相当于一个模块）：
        C++ std::cout                 ≈ import math              后写 math.sqrt
        C++ using std::cout;          ≈ from math import sqrt    后写 sqrt
        C++ using namespace std;      ≈ from math import *       后写 sqrt（同样容易冲突）

4. :: 都能用在哪（不止命名空间）
    命名空间::名字       std::sqrt(16.0)、Math::add(2, 3)
    类名::静态成员        MyClass::count、MyClass::create()
    类名::嵌套类型        std::vector<int>::iterator
    枚举名::枚举值        Color::Red（有作用域枚举 enum class）
    ::名字               显式访问全局，如本例的 ::value
    注意别和对象成员混淆：对象方法用 .（s.size()），对象指针用 ->（p->size()），
    不能写 s::size()。:: 是「范围级别」访问，. 与 -> 是「对象级别」访问。

5. 名字遮蔽：函数内的 value 会挡住全局 value，写 ::value 取全局的那个。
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
