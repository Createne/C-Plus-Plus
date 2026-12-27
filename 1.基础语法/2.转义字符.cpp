#include<iostream>
using namespace std;
//单行注释
/*多行注释*/



int main()
{

	//转义字符
	
	//换行符\n
	cout << "helloworld" <<  endl;
	cout << "helloworld\n";

    //反斜杠\\,要输出一个放斜杠得写两个上去，
	cout << "\\" << endl;
 
    //水平制表符 \t 整齐输出数据
	cout << "a\thelloworld" << endl;
	cout << "aa\thelloworld" << endl;
	cout << "aaa\thelloworld" << endl;
	cout << "aaaa\thelloworld" << endl;

	return 0;
}

