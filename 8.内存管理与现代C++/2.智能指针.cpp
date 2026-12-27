#include <iostream>
#include <memory>
using namespace std;

int main() {
    auto p = make_unique<int>(10);        // 独占所有权，离开作用域自动释放
    cout << "unique_ptr: " << *p << endl;

    auto sp1 = make_shared<int>(20);      // 共享所有权，引用计数
    auto sp2 = sp1;
    cout << "shared_ptr: " << *sp2 << ", 引用计数: " << sp1.use_count() << endl;
    return 0;
}
