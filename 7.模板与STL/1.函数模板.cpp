/**
【函数模板】
定义：函数模板是用类型参数（template <typename T>）编写的通用函数蓝图。
作用：避免为不同数据类型重复编写逻辑相同的函数，实现类型无关的代码复用。
注意事项：
1. 模板定义通常要放在头文件或调用它的同一 .cpp 中，以便编译时实例化，不能像普通函数那样分离到另一个 .cpp；
2. T 由实参推导，推导失败或有二义性会编译报错；
3. 特定类型需特殊处理时用模板特化。
*/
#include <iostream>
#include <string>
using namespace std;

// 单个类型参数：编译器由实参推导 T
template <typename T>
T myMax(T a, T b)
{
    return a > b ? a : b;
}

// 多个类型参数：两个实参可以是不同类型
template <typename T1, typename T2>
void printPair(const T1& a, const T2& b)
{
    cout << "(" << a << ", " << b << ")" << endl;
}

// 非类型模板参数：编译期确定的数组长度
template <typename T, int N>
int arraySize(const T (&arr)[N])
{
    return sizeof(arr) / sizeof(arr[0]);
}

int main()
{
    cout << "myMax(3, 5) = " << myMax(3, 5) << endl;
    cout << "myMax(3.5, 1.2) = " << myMax(3.5, 1.2) << endl;
    cout << "显式指定 T=double：" << myMax<double>(3, 3.5) << endl;
    cout << "myMax(string)：" << myMax(string("apple"), string("banana")) << endl;

    printPair(10, "分");
    int arr[] = {1, 2, 3, 4, 5};
    cout << "数组元素个数 = " << arraySize(arr) << endl;

    return 0;
}
