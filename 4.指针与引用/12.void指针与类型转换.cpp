/**
【void* 无类型指针】
定义：可接收任意对象地址的指针，不绑定具体数据类型。
作用：编写与具体类型无关的接口，如内存拷贝 memcpy、通用回调参数。
注意事项：
1. void* 不能直接解引用，也不能做 +1 运算（编译器不知道步长），使用前须先转回具体类型；
2. 不能用来指向函数。

【C++ 显式类型转换】
定义：static_cast、const_cast、reinterpret_cast 是 C++ 显式转换的常用三种。
作用：static_cast 做安全的编译期转换；const_cast 去除 const；
    reinterpret_cast 按字节重新解释地址，用于底层处理。
注意事项：
1. static_cast 不能去掉 const；
2. const_cast 去掉后若改写原 const 对象是未定义行为；
3. reinterpret_cast 不做任何检查，随意转换再解引用极易崩溃，应尽量避免。
*/
#include <iostream>
using namespace std;

int main()
{
    int a = 65;
    void* vp = &a; // 任意对象地址都能存入 void*
    cout << "void* 保存的地址：" << vp << endl;
    // cout << *vp;      // 错误：void* 不知道读几个字节，不能解引用
    // vp + 1;           // 错误：void* 没有步长，不能做指针运算

    int* ip = static_cast<int*>(vp); // 转回原类型后安全使用
    cout << "转回 int* 后 *ip = " << *ip << endl;

    // 按字节观察 int 在内存中的存储（小端机器上低位字节在前）
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&a);
    cout << "按字节读取第一个字节 = " << static_cast<int>(bytes[0])
         << "（即字符 '" << static_cast<char>(bytes[0]) << "'）" << endl;

    // const_cast 仅用于「原本不是 const，却被 const 指针指向」的场景
    const int* cp = &a;
    int* mutableP = const_cast<int*>(cp);
    *mutableP = 66;
    cout << "去掉 const 后 a = " << a << endl;

    // 数值与指针的显式转换（仅演示语法，非必要不使用）
    int addr = static_cast<int>(reinterpret_cast<long long>(ip) & 0xFFFFFFFF);
    cout << "地址低 32 位 = " << addr << endl;

    return 0;
}
