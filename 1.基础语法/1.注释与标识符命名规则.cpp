/**
【注释】
定义：写给阅读者的说明文字，编译时会忽略。
作用：解释代码意图，方便自己回顾与他人协作。
注意事项：
1. // 单行注释到行尾，斜杠加星号开头的块注释可跨行但不可嵌套；
2. 块注释正文里若出现星号紧跟斜杠会提前闭合注释，写注释时要避免。

【标识符命名规则】
定义：标识符是变量、函数、类等的名字，由字母、数字、下划线组成，首字符不能是数字。
作用：用合法且有含义的名字提升代码可读性与可维护性。
注意事项：
1. 区分大小写，不能使用关键字；
2. 建议见名知意，如 studentAge 而非 a。
*/
#include <iostream>
using namespace std;

// 单行注释示例
/* 多行（块）注释示例 */

int main()
{
    // 合法标识符：见名知意，常用驼峰或下划线风格
    int studentAge = 18;
    int max_score = 100;
    double averageScore = 88.5;
    cout << "年龄：" << studentAge
         << "，满分：" << max_score
         << "，均分：" << averageScore << endl;

    // 区分大小写：age 与 Age 是两个不同的变量
    int age = 18;
    int Age = 20;
    cout << "age = " << age << ", Age = " << Age << endl;

    // 以下是非法标识符，取消注释会编译失败：
    // int 2ndPlace = 1;   // 错误：不能以数字开头
    // int int = 10;       // 错误：不能使用关键字
    // int user-name = 1;  // 错误：不能包含连字符 -

    return 0;
}
