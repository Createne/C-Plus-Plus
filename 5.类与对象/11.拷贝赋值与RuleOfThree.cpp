/**
【拷贝赋值运算符】
定义：operator= 用已有对象给另一个已存在的对象赋值。
作用：让 a = b 后两个对象各自拥有独立内存，避免重复释放或内存泄漏。
注意事项：
1. 应先处理自赋值（if (this == &other) return *this;），否则先 delete 会毁掉自己的数据；
2. 先分配新内存再释放旧内存，可在 new 失败时保持原对象不变。
【Rule of Three】
定义：自定义析构、拷贝构造、拷贝赋值三者通常需同时实现的经验法则。
作用：保证持有堆资源的类在拷贝、赋值与销毁时资源管理一致。
注意事项：
1. 漏掉其中任意一个都可能导致浅拷贝、重复释放或内存泄漏；
2. 现代 C++ 还常补上移动构造与移动赋值构成 Rule of Five，或直接用智能指针省去手写。
*/
#include <iostream>
#include <cstring>
using namespace std;

class Buffer
{
private:
    char* data;
public:
    Buffer(const char* s = "")
    {
        data = new char[strlen(s) + 1];
        strcpy(data, s);
    }
    // 拷贝构造：为新对象申请独立内存
    Buffer(const Buffer& other)
    {
        data = new char[strlen(other.data) + 1];
        strcpy(data, other.data);
    }
    // 拷贝赋值：处理自赋值 + 先申请后释放
    Buffer& operator=(const Buffer& other)
    {
        if (this == &other)
        {
            return *this;
        }
        char* newData = new char[strlen(other.data) + 1];
        strcpy(newData, other.data);
        delete[] data;
        data = newData;
        return *this;
    }

    ~Buffer()
    {
        delete[] data;
    }

    void show() const
    {
        cout << data << endl;
    }
};

int main()
{
    Buffer a("hello");
    Buffer b("world");
    b = a;       // 调用拷贝赋值
    b = b;       // 自赋值也应安全
    a.show();
    b.show();

    return 0;
}
