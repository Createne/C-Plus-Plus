#include<iostream>
using namespace std;

int main() {
	//定义方式1：数据类型 数组名[元素个数];
	int score[10];
	//利用下标赋值
	score[0] = 100;  score[1] = 99;  score[2] = 85;
	for (int i = 0; i < 3; i++) { cout << score[i] << " "; }cout << endl;


	//定义方式2：数据类型 数组名[元素个数] = {值1，值2 ，值3 ...};
	//如果{}内不足10个数据，剩余数据用0补全   如果{}内超过10个数据，会报错
	int score2[10] = { 100, 90,80,70,60,50,40,30,20,10 };
	for (int i = 0; i < 10; i++) { cout << score2[i] << " "; }cout << endl;


	//定义方式3：数据类型 数组名[] = {值1，值2 ，值3 ...}; 由编译器根据初始化列表推断长度
	int score3[] = { 100,90,80,70,60,50,40,30,20,10 };
	for (int i = 0; i < 10; i++){cout << score3[i] << " ";}  cout << endl;

	return 0;
}
