/**
【空指针 nullptr】
定义：不指向任何有效内存的指针称为空指针，C++11 起用 nullptr 表示，其类型为 std::nullptr_t。
作用：表示「此指针当前没有目标」，作为函数可选参数的哨兵值，并在解引用前做安全判断。
注意事项：nullptr 不能隐式转成整数（0 可以），与函数重载搭配时不会误选 int 版本；
          不要解引用空指针（*p 会触发 0xC0000005 访问冲突崩溃）；
          旧代码里的 NULL 本质是 0，有重载歧义隐患，新代码统一用 nullptr。
*/
#include <iostream>
using namespace std;

void printValue(int* p)
{
    if (p == nullptr) // 解引用前必须判空
    {
        cout << "指针为空，跳过读取" << endl;
        return;
    }
    cout << "指针指向的值 = " << *p << endl;
}

void choose(int x)
{
    cout << "调用 int 版本：" << x << endl;
}

void choose(int* p)
{
    cout << "调用 int* 版本：" << (p == nullptr ? "空指针" : "非空") << endl;
}

int main()
{
    int* p = nullptr; // 推荐写法：初始化为空，避免成为野指针
    printValue(p);

    int a = 42;
    p = &a;
    printValue(p);

    cout << "nullptr == 0 ? " << (nullptr == 0 ? "true" : "false") << endl;
    cout << "sizeof(nullptr) = " << sizeof(nullptr) << " 字节" << endl;

    choose(nullptr); // nullptr 只会匹配指针版本，不会匹配 int 版本
    choose(0);       // 字面量 0 会匹配 int 版本，这正是 NULL 的隐患

    p = nullptr; // 不再使用时置空，防止误用旧地址
    return 0;
}
