/**
【shared_ptr 与 weak_ptr】
定义：shared_ptr 通过引用计数让多个指针共享同一对象；weak_ptr 是观察 shared_ptr 的非拥有型指针。
作用：共享资源（如缓存、图节点）的生命周期管理；weak_ptr 打破循环引用并安全探测对象是否还存活。
注意事项：两个 shared_ptr 互相持有会形成循环引用，引用计数永不归零导致内存泄漏，需把其中一方改为 weak_ptr；
          weak_ptr 不能直接访问对象，要调用 lock() 得到临时 shared_ptr 并判空后再用；
          use_count() 仅用于调试，不要依赖它做业务逻辑判断。
*/
#include <iostream>
#include <memory>
#include <string>
using namespace std;

class Node
{
public:
    string name;
    shared_ptr<Node> next;  // 强引用：会延长对方生命周期
    weak_ptr<Node> observer; // 弱引用：不增加引用计数

    Node(string n) : name(n)
    {
        cout << "创建节点 " << name << endl;
    }

    ~Node()
    {
        cout << "销毁节点 " << name << endl;
    }
};

int main()
{
    auto a = make_shared<Node>("A");
    auto b = make_shared<Node>("B");

    a->next = b;            // A 持有 B
    b->observer = a;        // B 只观察 A，避免循环引用
    cout << "A 的引用计数 = " << a.use_count() << endl;

    if (shared_ptr<Node> p = b->observer.lock())
    {
        cout << "通过 weak_ptr 成功访问：" << p->name << endl;
    }

    a.reset();              // 释放 A，其持有的 B 也会自动释放
    cout << "A 释放后，B 的观察目标是否还在：" << (b->observer.expired() ? "否（已销毁）" : "是") << endl;

    return 0;
}
