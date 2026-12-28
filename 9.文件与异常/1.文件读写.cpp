/**
【ofstream 写文件】
定义：定义在 <fstream> 中的输出文件流类，用于向磁盘写入文本。
作用：把程序数据持久化到文件，便于下次运行读取或与他人交换。
注意事项：
1. 打开后应检查 is_open()，路径不存在或权限不足都会失败；
2. 默认覆盖原文件，追加需加 ios::app；
3. 流对象析构时自动关闭并刷新缓冲。

【ifstream 读文件】
定义：定义在 <fstream> 中的输入文件流类，用于从磁盘读取文本。
作用：读取外部配置文件与数据文件。
注意事项：
1. getline 与 >> 混用时，先用 ignore() 清掉残留换行符；
2. 读取循环要判断流状态，避免把最后一次失败读取的结果当成有效数据。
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
