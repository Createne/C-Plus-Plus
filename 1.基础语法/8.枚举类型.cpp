/**
【传统枚举 enum】
定义：把一组有名字的整型常量集中定义的类型，值默认从 0 开始递增。
作用：用 Monday、Tuesday 等可读名字替代魔法数字 0、1、2。
注意事项：
1. 枚举值会隐式转成整数，且名字暴露在外层作用域，容易冲突；
2. 新代码建议改用 enum class。

【强类型枚举 enum class】
定义：带作用域的枚举类型，如 enum class Weekday { Monday, Tuesday };。
作用：限定取值范围，用 Weekday::Monday 访问，避免名字污染与类型混用。
注意事项：
1. 不会隐式转成 int，需要显式 static_cast；
2. 不同 enum class 之间不能直接比较，更安全，优先使用。
*/
#include <iostream>
using namespace std;

// 传统枚举：枚举值默认从 0 开始，可手动指定起始值
enum Color
{
    Red = 1,
    Green,
    Blue
};

// 强类型枚举：作用域限定在 Weekday 内，不与外部名字冲突
enum class Weekday
{
    Monday = 1,
    Tuesday,
    Wednesday,
    Thursday,
    Friday,
    Saturday,
    Sunday
};

void printDay(Weekday day)
{
    switch (day)
    {
    case Weekday::Monday:
        cout << "星期一：开始新的一周" << endl;
        break;
    case Weekday::Saturday:
    case Weekday::Sunday:
        cout << "周末：注意休息" << endl;
        break;
    default:
        cout << "工作日：认真学习 C++" << endl;
        break;
    }
}

int main()
{
    Color c = Green;
    cout << "Color::Green = " << c << endl; // 传统枚举可直接当整数输出

    Weekday today = Weekday::Tuesday;
    printDay(today);

    // enum class 转整数必须显式转换
    int dayNumber = static_cast<int>(Weekday::Friday);
    cout << "星期五是本周第 " << dayNumber << " 天" << endl;

    return 0;
}
