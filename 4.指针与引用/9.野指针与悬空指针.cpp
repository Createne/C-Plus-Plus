/**
【野指针】
定义：指向非法或不确定地址的指针，常见成因是定义时未初始化。
作用：理解未初始化指针的危害，养成定义即初始化的习惯。
注意事项：
1. 解引用野指针属于未定义行为，可能崩溃也可能悄悄破坏数据，最难排查；
2. 定义指针一律初始化为 nullptr。

【悬空指针】
定义：原本指向有效对象，但目标已被释放或销毁后仍未置空的指针。
作用：识别 delete 后未置空、返回局部或临时变量地址等典型错误。
注意事项：
1. delete 后立即置 nullptr；
2. 绝不返回局部变量或局部数组的地址；
3. 解引用悬空指针同样会触发未定义行为或 0xC0000005 访问冲突。
*/
#include <iostream>
using namespace std;

int* createOnHeap()
{
    int* p = new int(100); // 堆上分配，函数返回后依然有效
    return p;
}

// 危险写法演示（仅作说明，不要调用）：返回局部变量地址
// int* bad()
// {
//     int local = 10;
//     return &local;   // 函数结束 local 即销毁，得到悬空指针
// }

int main()
{
    // 成因 1：未初始化的局部指针，里面是随机地址
    // int* wild;          // 不要这样写
    // cout << *wild;      // 可能直接崩溃
    int* safe = nullptr; // 正确：先置空

    // 成因 2：delete 后指针仍指向已释放的内存
    int* p = new int(42);
    cout << "释放前 *p = " << *p << endl;
    delete p;
    p = nullptr; // 关键：释放后立即置空，避免悬空指针
    if (p == nullptr)
    {
        cout << "delete 后置 nullptr，无法再误用旧地址" << endl;
    }

    // 成因 3：把局部变量的地址交给更长寿的指针
    int x = 7;
    safe = &x;
    cout << "x 仍在作用域内，*safe = " << *safe << endl;
    // 若 x 所在代码块结束而 safe 仍被使用，safe 就变成悬空指针

    int* heap = createOnHeap();
    cout << "堆对象 *heap = " << *heap << endl;
    delete heap;
    heap = nullptr;

    return 0;
}
