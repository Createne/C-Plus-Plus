#include <iostream>
using namespace std;

int main() {
    int score = 85;
    if (score >= 90) cout << "优秀" << endl;
    else if (score >= 60) cout << "及格" << endl;
    else cout << "不及格" << endl;

    int day = 3;
    switch (day) {          // 每个 case 末尾要写 break，否则会穿透到下一个 case
    case 1: cout << "周一" << endl; break;
    case 2: cout << "周二" << endl; break;
    case 3: cout << "周三" << endl; break;
    default: cout << "其他" << endl; break;
    }
    return 0;
}
