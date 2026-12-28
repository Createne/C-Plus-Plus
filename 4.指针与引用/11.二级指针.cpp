/**
【二级指针】
定义：二级指针是「指向指针的指针」，类型为 int**，保存的是某个 int* 变量的地址。
作用：在函数中修改调用方的指针本身（如让外部指针指向新分配的堆内存），或操作指针数组。
注意事项：
1. *pp 得到被指向的一级指针，**pp 才是最终数据；
2. 改指针指向要写 *pp = 新地址，写 pp = 新地址只改了形参副本，对外部毫无影响；
3. 记得对 *pp 判空后再解引用。
*/
#include <iostream>
using namespace std;

// 通过二级指针，让调用方的 p 指向新分配的内存
void allocate(int** pp)
{
    if (pp == nullptr)
    {
        return;
    }
    *pp = new int(88); // 修改外部指针变量本身
}

// 对比：只传一级指针，函数内改的是形参副本，外部 p 不变
void allocateWrong(int* p)
{
    static int other = 99;
    p = &other; // 仅修改了局部副本，外部指针不受影响
    cout << "  函数内 p 改指向 " << *p << "，但外部指针不变" << endl;
}

int main()
{
    int a = 10;
    int* p = &a;
    int** pp = &p;

    cout << "a = " << a << endl;
    cout << "*p = " << *p << endl;
    cout << "**pp = " << **pp << endl;
    cout << "*pp == p ? " << (*pp == p ? "true" : "false") << endl;

    **pp = 20; // 通过二级指针修改 a
    cout << "通过 **pp 修改后 a = " << a << endl;

    int* q = nullptr;
    allocate(&q);
    cout << "allocate 后 *q = " << *q << endl;
    delete q;
    q = nullptr;

    int* r = nullptr;
    allocateWrong(r);
    cout << "allocateWrong 后 r 仍为 nullptr ? " << (r == nullptr ? "true" : "false") << endl;

    return 0;
}
