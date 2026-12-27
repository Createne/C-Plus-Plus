#include <iostream>
#include <cstring>
using namespace std;

int main() {
    char s1[] = "hello";                 // 末尾自动补 '\0'
    char s2[] = {'C', '+', '+', '\0'};   // 逐个字符初始化必须手动加 '\0'
    cout << s1 << " " << s2 << endl;
    cout << "strlen: " << strlen(s1) << " (不含结束符)" << endl;

    if (strcmp(s1, "hello") == 0) cout << "s1 等于 hello" << endl;
    char buf[16] = {};
    strcpy(buf, s1);                     // 目标数组必须足够大，否则缓冲区溢出
    cout << "拷贝结果: " << buf << endl;
    return 0;
}
