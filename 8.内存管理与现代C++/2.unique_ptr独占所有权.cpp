/**
【unique_ptr 独占所有权】
定义：std::unique_ptr 是独占所有权的智能指针，同一时刻只能有一个 unique_ptr 指向某块动态内存。
作用：离开作用域自动 delete 托管对象，无需手写析构，防止忘记释放或异常导致的内存泄漏。
注意事项：unique_ptr 不可拷贝，只能通过 std::move 转移所有权，转移后原指针变为 nullptr；
          优先用 make_unique（C++14 起）而非直接 new，避免异常安全问题；
          数组需写 unique_ptr<int[]>，单对象写 unique_ptr<int>，二者析构方式不同不可混用。
*/
#include <iostream>
#include <memory>
using namespace std;

class Connection
{
private:
    int id;

public:
    Connection(int id) : id(id)
    {
        cout << "连接 " << id << " 已建立" << endl;
    }

    ~Connection()
    {
        cout << "连接 " << id << " 已关闭" << endl;
    }

    void send() const
    {
        cout << "通过连接 " << id << " 发送数据" << endl;
    }
};

int main()
{
    unique_ptr<Connection> conn = make_unique<Connection>(1);
    conn->send();

    // 所有权转移：conn2 接管对象，conn 变空
    unique_ptr<Connection> conn2 = move(conn);
    cout << "转移后 conn 是否为空：" << (conn == nullptr ? "是" : "否") << endl;
    conn2->send();

    unique_ptr<int[]> arr = make_unique<int[]>(3); // 数组形式
    arr[0] = 10;
    arr[1] = 20;
    cout << "数组元素 arr[1] = " << arr[1] << endl;

    cout << "main 结束，智能指针自动释放资源" << endl;
    return 0;
}
