/**
【枚举类型】
定义：枚举是把一组有名字的整型常量集中定义的类型，分为传统 enum 与强类型 enum class。
作用：用 Weekday::Monday 这类可读名字替代魔法数字 0、1、2，限定取值范围，减少写错常量的概率。
注意事项：enum 的枚举值会隐式转成整数并可能污染外层作用域；enum class 不会隐式转 int，
          需要显式 static_cast，且不同 enum class 之间不能直接比较，更安全，优先使用。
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
