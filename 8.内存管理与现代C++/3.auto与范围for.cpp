#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {1, 2, 3, 4};
    auto sum = 0;                       // auto 自动推导类型
    for (const auto& x : v) sum += x;   // const 引用避免不必要的拷贝
    cout << "sum = " << sum << endl;
    return 0;
}
