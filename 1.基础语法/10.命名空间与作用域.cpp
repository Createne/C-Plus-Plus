/**
命名空间与作用域：把「名字放在哪里、怎么找到它、能活多久」一次讲清。

一、命名空间是什么
    命名空间（namespace）用来给名字分组，避免不同来源的同名标识符打架。
    本例 Math 与 Physics 各有一个 value 和一个 add，互不冲突；
    访问写法是「命名空间名::成员名」，如 Math::add(2, 3)。
    :: 叫作用域解析运算符，用来指明某个名字属于哪个范围。

二、std 与 using namespace std; 是什么意思
    std 是 C++ 标准库的命名空间：cout、cin、string、vector、endl 全名其实是
    std::cout、std::cin、std::string、std::vector、std::endl。
    using namespace std; 相当于说「接下来没带前缀的名字，在当前作用域找不到就去 std 里找」，
    于是可以写 cout << "hello" << endl;，省去每次写 std::。
    不写它就必须写全名 std::cout << "hello" << std::endl;，两者完全等价。

三、三种引入风格怎么选（写在 #include 之后、main 之前；也可写在函数内部只对该函数生效）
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

四、:: 都能用在哪（不止命名空间）
    命名空间::名字       std::sqrt(16.0)、Math::add(2, 3)
    类名::静态成员        MyClass::count、MyClass::create()
    类名::嵌套类型        std::vector<int>::iterator
    枚举名::枚举值        Color::Red（有作用域枚举 enum class）
    ::名字               显式访问全局，如本例的 ::value
    注意别和对象成员混淆：对象方法用 .（s.size()），对象指针用 ->（p->size()），
    不能写 s::size()。:: 是「范围级别」访问，. 与 -> 是「对象级别」访问。

五、名字遮蔽与 ::value（对应 showScope 中的 value）
    未限定名字按「局部 → 外层 → 全局」就近查找，所以函数内的 value 是局部的 5，不是全局的 100。
    其它命名空间的名字不会自动搜到，必须写 Math::value，或先用 using 引入。
    要访问被局部遮蔽的全局变量，就在名字前加 ::，写成 ::value。

六、生命周期：普通局部变量 vs static 局部变量（对应 counter）
    普通局部变量每次调用函数重新创建、函数返回即销毁，值不保留。
    static int counter = 0 只在第一次执行到这一行时初始化，之后一直留在静态区，
    函数结束不销毁，所以连续两次调用 showScope() 会看到 counter 从 1 变到 2。
    全局变量 value 也在静态区，未手动初始化默认为 0；普通局部变量不初始化则是随机值。

七、顺带澄清「调用库函数」
    C++ 的库 = 头文件（.h/.hpp，提供声明）+ 库文件（.a/.lib/.so/.dll，提供实现）。
    #include <iostream> 让 std::cout 的声明可见，链接器再把实现接进来；
    第三方库同理：#include <Eigen/Dense> 后用 Eigen::MatrixXd，
    #include <opencv2/opencv.hpp> 后用 cv::imread(...)，语法仍是「命名空间::名字」。

阅读顺序：main() 看两个命名空间如何区分同名成员 → 两次调用 showScope() 观察遮蔽与 counter 累加。
*/
#include <iostream>
using namespace std; // 学习示例用：等价于之后每个标准库名字都带 std::；头文件里不要写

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
