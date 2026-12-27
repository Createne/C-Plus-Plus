#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

int main() {
    {
        ofstream out("demo.txt");        // 写文件（默认覆盖）
        out << "姓名: 张三" << endl << "分数: 90" << endl;
    }                                    // 离开作用域自动关闭
    ifstream in("demo.txt");             // 读文件
    string line;
    while (getline(in, line)) cout << line << endl;
    in.close();
    remove("demo.txt");                  // 删除临时文件，保持目录干净
    return 0;
}
