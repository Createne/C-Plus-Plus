/**
【右值引用】
定义：形如 T&& 的引用类型，绑定即将销毁的临时对象。
作用：区分「可安全掏空资源」的临时对象与需保留的左值，是移动语义的语法基础。
注意事项：
1. std::move 本身不做任何移动，只是把左值转成右值引用；
2. 是否真的移动取决于类型是否提供移动版本的构造与赋值。
【移动语义】
定义：移动构造/移动赋值通过「接管资源」而非深拷贝来转移所有权。
作用：处理临时对象或显式 std::move 的对象时避免大块内存复制，
    显著提升 vector 扩容、返回大对象等场景的性能。
注意事项：
1. 被移动后的对象处于「有效但未指定」状态，只能析构或重新赋值，不要读取其具体值；
2. 移动构造函数应声明 noexcept，否则 vector 扩容时可能退回拷贝以保证异常安全。
*/
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

class BigData
{
private:
    int size;
    int* data;
public:
    BigData(int n) : size(n), data(new int[n])
    {
        cout << "构造并分配 " << n << " 个 int" << endl;
    }
    // 拷贝构造：深拷贝，成本高
    BigData(const BigData& other) : size(other.size), data(new int[other.size])
    {
        for (int i = 0; i < size; ++i)
        {
            data[i] = other.data[i];
        }
        cout << "拷贝构造（深拷贝）" << endl;
    }
    // 移动构造：直接接管指针，再把源置空
    BigData(BigData&& other) noexcept : size(other.size), data(other.data)
    {
        other.data = nullptr;
        other.size = 0;
        cout << "移动构造（接管资源，零拷贝）" << endl;
    }

    ~BigData()
    {
        delete[] data;
    }

    int getSize() const
    {
        return size;
    }
};

int main()
{
    BigData a(1000);
    BigData b = std::move(a); // 触发移动构造，而非拷贝构造
    cout << "b 持有 size = " << b.getSize() << endl;

    vector<BigData> vec;
    vec.push_back(BigData(10)); // 临时对象直接移动进 vector
    vec.emplace_back(20);       // 原地构造，连移动都省去

    return 0;
}
