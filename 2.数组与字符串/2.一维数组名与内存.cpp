/**
【一维数组名与内存】
定义：数组名代表数组首元素的地址，是地址常量，不可被赋值修改。
作用：计算数组长度、获取首地址，为后续用指针操作数组打基础。
注意事项：
1. sizeof(arr) / sizeof(arr[0]) 只在数组未退化的作用域有效；
2. 数组作函数参数会退化为指针，函数内无法据此求元素个数；
3. arr 与 &arr[0] 地址值相同但类型不同，&arr 指向整个数组。
*/

#include <iostream>
using namespace std;

int main()
{
    int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // 用途1：获取数组占用的内存空间
    cout << "整个数组所占内存空间为： " << sizeof(arr) << endl;
    cout << "每个元素所占内存空间为： " << sizeof(arr[0]) << endl;
    cout << "数组的元素个数为： " << sizeof(arr) / sizeof(arr[0]) << endl;

    // 用途2：获取数组首地址
    // 64 位程序地址超过 int 范围，强转 (int) 会截断，这里用 long long 输出
    cout << "数组首地址为： " << (long long)arr << endl;
    cout << "数组中第一个元素地址为： " << (long long)&arr[0] << endl;
    cout << "数组中第二个元素地址为： " << (long long)&arr[1] << endl;

    // arr = 100;  // 错误：数组名是常量，不可以赋值
    return 0;
}
