/**
【指针与数组：冒泡排序】
定义：冒泡排序是相邻元素两两比较、按轮次把较大元素逐步「浮」到末尾的排序算法。
作用：练习用指针遍历数组，并理解数组参数退化与经典排序的实现。
注意事项：
1. 数组名作函数参数会退化为指针，必须额外传入元素个数，函数内 sizeof 无法得到数组长度；
2. 内层循环上界要随轮次递减以避免越界；
3. 冒泡排序为 O(n²)，仅适合教学或小规模数据。
*/

#include <iostream>
using namespace std;

void bubble(int* arr, int len)   // 冒泡排序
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

void print(int* arr, int len)    // 打印数组
{
    for (int i = 0; i < len; i++)
    {
        cout << arr[i] << "  ";
    }
    cout << endl;
}

int main()
{
    int arr[10] = {78, 12, 36, 24, 66, 42, 49, 98, 84, 24};
    int len = sizeof(arr) / sizeof(arr[0]);

    // 当数组名作为函数参数传入时，会退化为指向首元素的指针
    bubble(arr, len);
    print(arr, len);

    return 0;
}
