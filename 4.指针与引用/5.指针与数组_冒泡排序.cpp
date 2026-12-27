#include<iostream>
using namespace std;

void bubble(int* arr, int len)//冒泡排序
{
	for (int i = 0; i < len - 1; i++)
	{
		for (int j = 0; j < len - i - 1; j++)
		{
			if (arr[j] > arr[j + 1])
			{
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}
}

void print(int* arr, int len)//打印数组
{
	for (int i = 0; i < len; i++)
	{ cout << arr[i] << "  ";}
}

int main()
{
	int arr[10] = { 78,12,36,24,66,42,49,98,84,24 };
	int len = sizeof(arr) / sizeof(arr[0]);
	//当数组名传入到函数作为参数时，被退化为指向首元素的指针
	bubble(arr, len);
	print(arr, len);
	return 0;
}
