#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> v = {3, 1, 4, 1, 5};
    int threshold = 2;
    // [threshold] 按值捕获外部变量；[&] 表示按引用捕获
    int cnt = count_if(v.begin(), v.end(),
                       [threshold](int x) { return x > threshold; });
    cout << "大于 " << threshold << " 的元素个数: " << cnt << endl;
    return 0;
}
