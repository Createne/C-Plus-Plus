/**
 * 【文件读写】
 * 定义：ofstream 用于写文件，ifstream 用于读文件，均定义在 <fstream> 中。
 * 原理：ofstream 默认以覆盖模式打开文件，getline 逐行读取直到文件结束；
 *       流对象离开作用域时自动关闭并刷新缓冲区，也可用 close() 手动关闭。
 * 作用：把程序数据持久化到磁盘，或读取外部文本配置与数据文件。
 */

#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
using namespace std;

int main()
{
    {
        ofstream out("demo.txt");        // 写文件（默认覆盖）
        out << "姓名: 张三" << endl << "分数: 90" << endl;
    }                                    // 离开作用域自动关闭

    ifstream in("demo.txt");             // 读文件
    string line;
    while (getline(in, line))
    {
        cout << line << endl;
    }
    in.close();
    remove("demo.txt");                  // 删除临时文件，保持目录干净

    return 0;
}
