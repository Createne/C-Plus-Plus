#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {
    map<string, int> score = {{"张三", 90}, {"李四", 85}};
    score["王五"] = 95;                    // 插入或修改
    for (const auto& [name, val] : score)  // C++17 结构化绑定，按 key 有序
        cout << name << ": " << val << endl;
    cout << "张三: " << (score.count("张三") ? score["张三"] : -1) << endl;
    return 0;
}
