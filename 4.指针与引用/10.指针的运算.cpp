/**
【指针的运算】
定义：指针支持与整数加减、同类型指针相减及关系比较，运算单位是该指针所指类型的大小（sizeof(T)）。
作用：p + 1 自动跨过一个元素，p2 - p1 得到两指针之间相隔的元素个数，是用指针遍历数组的底层机制。
注意事项：
1. 只有指向同一数组（或同一数组末尾后一位）的指针才能相减和比较；
2. 越界访问（如 p + n）属于未定义行为；
3. void* 不能直接做加减运算，因编译器不知道步长。
*/
#include <iostream>
using namespace std;

int main()
{
    int arr[5] = {10, 20, 30, 40, 50};
    int* p = arr; // 指向 arr[0]

    cout << "步长 sizeof(int) = " << sizeof(int) << " 字节" << endl;
    cout << "*p = " << *p << endl;
    cout << "*(p + 2) = " << *(p + 2) << "（地址增加 " << 2 * sizeof(int) << " 字节）" << endl;

    // 用指针遍历数组
    int* end = arr + 5; // 合法：指向末尾元素之后的位置，但不可解引用
    for (int* q = arr; q < end; ++q)
    {
        cout << *q << " ";
    }
    cout << endl;

    // 同数组指针相减得到元素个数，不是字节数
    cout << "元素个数 end - arr = " << end - arr << endl;

    // p++ 与 *(p++) 的区别：先取当前值，再移动指针
    // 注意：不要在同一条输出语句里既写 *(p++) 又读 *p（求值顺序未定义）
    p = arr;
    cout << "*(p++) = " << *(p++) << endl;
    cout << "现在 p 指向 " << *p << endl;

    return 0;
}
