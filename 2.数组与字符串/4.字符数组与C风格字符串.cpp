/**
 * 【字符数组与 C 风格字符串】
 * 定义：C 风格字符串是以空字符 '\0' 结尾的 char 数组。
 * 原理：字符串字面量会自动在末尾补 '\0'，逐字符初始化则需手动添加；
 *       <cstring> 中的 strlen、strcmp、strcpy 都依赖这个结束符判断边界。
 * 作用：兼容 C 接口并理解字符串底层存储；新代码更推荐使用 std::string。
 */

#include <iostream>
#include <cstring>
using namespace std;

int main()
{
    char s1[] = "hello";                 // 末尾自动补 '\0'
    char s2[] = {'C', '+', '+', '\0'};   // 逐个字符初始化必须手动加 '\0'
    cout << s1 << " " << s2 << endl;
    cout << "strlen: " << strlen(s1) << " (不含结束符)" << endl;

    if (strcmp(s1, "hello") == 0)
    {
        cout << "s1 等于 hello" << endl;
    }

    char buf[16] = {};
    strcpy(buf, s1);                     // 目标数组必须足够大，否则缓冲区溢出
    cout << "拷贝结果: " << buf << endl;

    return 0;
}
