/**
 * 【智能指针】
 * 定义：智能指针是管理动态对象生命周期的类模板，离开作用域时自动释放所托管的对象。
 * 原理：unique_ptr 独占所有权、不可拷贝；shared_ptr 用引用计数共享所有权，
 *       计数归零时自动释放对象；make_unique / make_shared 是推荐的创建方式。
 * 作用：消除手动 delete，防止忘记释放或异常提前退出造成的内存泄漏。
 */

#include <iostream>
#include <memory>
using namespace std;

int main()
{
    auto p = make_unique<int>(10);        // 独占所有权，离开作用域自动释放
    cout << "unique_ptr: " << *p << endl;

    auto sp1 = make_shared<int>(20);      // 共享所有权，引用计数
    auto sp2 = sp1;
    cout << "shared_ptr: " << *sp2
         << ", 引用计数: " << sp1.use_count() << endl;

    return 0;
}
