/**
命名空间与作用域：这份代码回答三个问题 —— 名字放在哪里、怎么找到它、能活多久。

一、命名空间：给名字分房间（对应 Math、Physics 两个 namespace）
    Math::value 和 Physics::value 可以同名而不冲突，add 函数同理。
    访问写法是「命名空间名::成员名」，例如 Math::add(2, 3)。
    用 using namespace std; 可以省去 std:: 前缀，但不要写在头文件里，
    否则这些名字会被导入到每一个包含它的文件中，容易引发冲突；更稳妥的是逐个引入，如 using std::cout;。

二、名字遮蔽与 ::：就近查找，需要时显式点名全局（对应 showScope 中的 value）
    函数内写 value 时，编译器先找最近的局部作用域，所以拿到的是局部的 5，而不是全局的 100。
    要访问被遮蔽的全局变量，就在名字前加 ::，写成 ::value。
    未限定名字的查找顺序：局部 → 外层 → 全局；其它命名空间的名字不会自动搜到，
    必须写「命名空间名::成员名」，或先用 using 引入。

三、生命周期：普通局部变量每次重建，static 局部变量只初始化一次（对应 counter）
    普通局部变量每次调用函数都会重新创建，函数返回即销毁，值不保留。
    static int counter = 0 只在第一次执行到这一行时初始化，之后一直留在静态区，
    函数结束后不会销毁，所以连续两次调用 showScope() 会看到 counter 从 1 变到 2。
    全局变量 value 也放在静态区，未手动初始化时默认为 0；普通局部变量不初始化则是随机值。

阅读顺序：先看 main() 中两个命名空间如何区分同名成员，再两次调用 showScope() 观察遮蔽与 counter 累加。
*/
#include <iostream>
using namespace std;

int value = 100; // 全局变量：整个文件可见，可用 ::value 显式访问

// 两个命名空间各有一套同名 value / add，彼此互不冲突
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
    int value = 5; // 局部变量：遮蔽全局 value，直接写 value 得到 5
    cout << "块内局部 value = " << value << endl;
    cout << "全局 value = " << ::value << endl; // :: 开头表示跳过局部，直接取全局

    static int counter = 0; // 静态局部变量：仅首次执行时初始化，函数结束后值仍保留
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
    showScope(); // 再次调用可观察 counter 从 1 累加到 2

    return 0;
}
