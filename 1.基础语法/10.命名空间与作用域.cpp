/**
【命名空间与作用域】
定义：namespace 把名字封装在独立作用域中，用 :: 限定访问；作用域决定变量在哪里可见、何时销毁。
作用：避免多人协作或引入多个库时函数名/变量名冲突，并明确全局、局部与块内数据的生命周期。
注意事项：头文件中不要写 using namespace std;（会把名字污染到所有包含它的文件）；
          ::x 表示访问全局 x；全局变量与静态局部变量存放在静态区，默认初始化为 0，
          普通局部变量存放在栈上，不初始化时值是随机的。
*/
#include <iostream>
using namespace std;

int value = 100; // 全局变量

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
    int value = 5; // 局部变量，屏蔽全局同名变量
    cout << "块内局部 value = " << value << endl;
    cout << "全局 value = " << ::value << endl;

    static int counter = 0; // 静态局部变量：只初始化一次，函数结束后不销毁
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
    showScope(); // 再次调用可观察 counter 累加

    return 0;
}
