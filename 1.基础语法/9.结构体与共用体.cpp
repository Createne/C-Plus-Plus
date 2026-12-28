/**
【struct 结构体】
定义：把多个不同类型的数据成员打包成一个自定义类型。
作用：描述「学生」「坐标」等由多个属性组成的复合对象。
注意事项：
1. struct 成员默认是 public（class 默认是 private）；
2. 各成员拥有独立内存，sizeof 受内存对齐影响，可能大于成员大小之和。

【union 共用体】
定义：让所有成员共享同一块内存，同一时刻只有一个成员有效。
作用：同一时刻只需保存一种类型的数据，节省内存。
注意事项：
1. 写入新成员会覆盖旧成员；
2. 含 string 等有构造/析构函数的成员不能安全放进 union；
3. 总大小至少能容纳最大的成员，并满足其对齐要求。
*/
#include <iostream>
#include <cstring>
using namespace std;

struct Student
{
    string name;
    int age;
    double score;
};

// 共用体：int 与 float 共用 4 字节，double 也共用同一空间（占 8 字节）
union Value
{
    int i;
    double d;
    char bytes[8];
};

int main()
{
    Student s = {"张三", 18, 92.5};
    cout << "姓名：" << s.name
         << "，年龄：" << s.age
         << "，成绩：" << s.score << endl;

    Value v;
    v.i = 65;
    cout << "按 int 读取：" << v.i << endl;
    // 同一块内存按 bytes 解释为字符，65 正好是 'A'
    cout << "按 char 读取：" << v.bytes[0] << endl;

    v.d = 3.14; // 覆盖之前写入的 int
    cout << "写入 double 后按 double 读取：" << v.d << endl;
    // 此时再读 v.i 已无意义，因为 int 的低 4 字节已被 double 覆盖
    cout << "union 大小：" << sizeof(Value) << " 字节" << endl;

    return 0;
}
