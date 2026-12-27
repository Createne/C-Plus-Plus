#include<iostream>
// 只引入需要的名字，避免自定义 swap 与 std::swap 产生重载歧义
using std::cout;
using std::endl;

//形参的变化不会影响实参，
//函数在调用之前要先定义，否则会报错，
// 代码是一行一行执行的，定义在后面不会被执行到就会报错，想要不报错得在调用前先声明

int swap(int a, int b);

int main()
{
	int num1 = 10, num2 = 20;
	swap(num1, num2);
	// 这里 num1、num2 依然是 10 和 20，因为 swap 接收的是值拷贝

	return 0;
}

int swap(int a, int b)
{
	cout << "a=" << a << "  " << "b=" << b << endl;
	int temp = a;
	a = b;
	b = temp;
	cout << "a=" << a << "  " << "b=" << b << endl;

	return 0;
}
