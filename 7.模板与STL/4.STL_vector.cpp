#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {3, 1, 4, 1, 5};
    v.push_back(9);
    for (int x : v) cout << x << " ";      // 范围 for 遍历
    cout << "\n大小: " << v.size() << ", 容量: " << v.capacity() << endl;
    return 0;
}
