/**
【重载 overload】
定义：同一个名字可以有多份定义，参数列表不同（个数、类型、顺序至少一项不同）。
    调用时编译器根据实参的类型和个数决定用哪一份。
注意事项：返回类型不参与区分；仅返回类型不同会编译报错。

【运算符重载】
定义：为自定义类型重新定义运算符的行为，本质是名字特殊的函数（operator+、operator<< 等）。
作用：让 p1 + p2、cout << p1 这类写法对自定义类自然成立，提升可读性。
格式：
    成员函数形式：返回类型 operator符号(右操作数) [const] { ... }  // 左操作数由 this 隐含
    非成员函数形式：返回类型 operator符号(全部操作数) { ... }
注意事项：
1. 不能对两个内置类型之间的运算符重载（至少一个操作数必须是自定义类型），
    也不能改变操作数个数、优先级和结合性；
2. << 的左操作数是 ostream 而非本类对象，要让 cout << p 生效只能写成非成员函数，
    需要访问私有成员时再用 friend 声明；
3. 不要重载 &&、||，会失去短路求值；
4. 前置 ++ 返回引用，后置 ++ 返回旧值（本例未涉及）。
*/
#include <iostream>
using namespace std;

class Person
{
public:
    Person(int age) : m_Age(age) {}

    // 成员函数形式重载 +
    // p1 + p2 被编译器翻译成 p1.operator+(p2)：左操作数由 this 隐含，参数表只写右操作数。
    // const Person&：引用避免拷贝，const 承诺不修改 other；末尾 const 承诺不修改 p1 自身。
    // 返回新的 Person（年龄之和），不是 p1 或 p2 本身；该重载只影响左操作数为 Person 的 +。
    Person operator+(const Person& other) const
    {
        return Person(m_Age + other.m_Age);
    }

    // friend 不是成员函数，只是授权这个非成员函数访问 Person 的私有成员；
    // 写在 public 或 private 下都不影响调用，只影响授权本身。
    friend ostream& operator<<(ostream& os, const Person& p);

private:
    int m_Age;
};

// 非成员函数形式重载 <<：cout << p 被翻译成 operator<<(cout, p)
// 左操作数是 cout（ostream）而非 Person，成员函数要求左操作数是本类对象，故只能写成非成员函数。
// 参数：ostream& 输出流（流对象不能拷贝，必须传引用）；const Person& 避免拷贝且不修改 p。
// 返回 ostream& 以支持链式输出：cout << p << endl 先得 (cout << p) 返回 cout，再输出 endl。
// 编译器靠 ADL（实参依赖查找）：看到右操作数 p 是 Person，就到 Person 所在命名空间找 operator<<。
// 流（stream）：按顺序流动的数据序列；输出流从程序流向外部（cout/文件），输入流从外部流入程序（cin）。
ostream& operator<<(ostream& os, const Person& p)
{
    return os << "年龄:" << p.m_Age; // 依次输出字符串与年龄，返回 os 供后续 << 继续使用
}

int main()
{
    Person p1(10);
    Person p2(20);
    cout << (p1 + p2) << endl; // p1 + p2 返回新的 Person(30)，再交给 << 输出
    return 0;
}
