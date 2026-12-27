#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

int main() {
    vector<int> v = {5, 2, 8, 1, 3};
    sort(v.begin(), v.end());                       // 升序排序
    cout << "排序后: ";
    for (int x : v) cout << x << " ";
    cout << "\n求和: " << accumulate(v.begin(), v.end(), 0) << endl;
    cout << "找到 8: " << (find(v.begin(), v.end(), 8) != v.end()) << endl;
    return 0;
}
