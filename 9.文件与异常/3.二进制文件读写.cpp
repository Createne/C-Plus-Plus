/**
【二进制文件读写】
定义：用 ios::binary 模式配合 write() / read() 按原样读写内存字节，不做文本换行转换。
作用：保存结构体、数组等二进制数据，读写效率高且能完整保留浮点与整数的原始表示。
注意事项：必须显式加 ios::binary，否则在 Windows 下 \n 会被转成 \r\n 破坏数据；
          write / read 的第二个参数是字节数，需用 sizeof 计算；读取前要判断是否成功，
          且二进制格式依赖平台字节序与结构体对齐，不适合跨语言或长期通用存储（宜用 JSON/文本）。
*/
#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

struct Record
{
    int id;
    double score;
    char name[16];
};

int main()
{
    const char* filename = "demo.bin";
    Record out = {101, 95.5, "Alice"};

    // 写二进制文件
    ofstream fout(filename, ios::binary);
    if (!fout.is_open())
    {
        cerr << "文件打开失败" << endl;
        return 1;
    }
    fout.write(reinterpret_cast<const char*>(&out), sizeof(out));
    fout.close();

    // 读二进制文件
    Record in{};
    ifstream fin(filename, ios::binary);
    if (!fin.is_open())
    {
        cerr << "文件读取失败" << endl;
        return 1;
    }
    fin.read(reinterpret_cast<char*>(&in), sizeof(in));
    if (fin.gcount() == static_cast<streamsize>(sizeof(in)))
    {
        cout << "读取成功：id=" << in.id
             << ", score=" << in.score
             << ", name=" << in.name << endl;
    }
    else
    {
        cout << "读取字节数不足" << endl;
    }
    fin.close();

    remove(filename); // 清理演示文件
    return 0;
}
