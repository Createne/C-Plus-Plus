/**
【引用做函数参数】
定义：把形参声明为引用类型（如 int&），使形参成为实参的别名。
作用：让函数能真正交换或修改外部变量，同时避免拷贝大对象带来的开销。
注意事项：
1. 实参必须是可寻址的左值，字面量 10 不能传给 int&（但可传给 const int&）；
2. 不修改实参时请加 const；
3. 从调用处看不出参数是否按引用传递，需查看函数声明。
*/

#include <iostream>
using namespace std;

void swapByValue(int a, int b)
{
    int t = a;
    a = b;
    b = t;
}

void swapByRef(int& a, int& b)
{
    int t = a;
    a = b;
    b = t;
}

int main()
{
    int x = 10;
    int y = 20;

    swapByValue(x, y);
    cout << "值传递后: x = " << x << ", y = " << y << endl;

    swapByRef(x, y);
    cout << "引用传递后: x = " << x << ", y = " << y << endl;

    return 0;
}
