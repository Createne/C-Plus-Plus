#include <iostream>
using namespace std;

template <typename T>
class Box {
public:
    explicit Box(T v) : m_Value(v) {}
    T get() const { return m_Value; }
private:
    T m_Value;
};

int main() {
    Box<int> ib(42);          // 类模板必须显式指定类型
    Box<double> db(3.14);
    cout << ib.get() << " " << db.get() << endl;
    return 0;
}
