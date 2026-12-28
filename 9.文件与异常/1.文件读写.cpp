/**
【文件读写】
定义：ofstream 用于写文件，ifstream 用于读文件，均定义在 <fstream> 中。
作用：把程序数据持久化到磁盘，或读取外部文本配置与数据文件。
注意事项：打开后应检查 is_open()，路径不存在或权限不足都会失败；ofstream 默认覆盖原文件，追加需加 ios::app；
    getline 与 >> 混用时，先用 ignore() 清掉残留换行符；流对象析构会自动关闭并刷新缓冲，也可手动 close()。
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
